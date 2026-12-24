#include "ffx/dma_channel.h"
/* Textured mesh renderer whose texture coordinates follow the view-space normals: back-face and guard-band culls
 * each triangle on VU0 and streams 20-triangle GIF packets from two alternating scratchpad banks.
 * The including file defines DRAW_TEXTURED_MESH, GET_PROJECTION_MATRICES, PROJECT_VERTICES, MATERIAL_BLEND,
 * MATERIAL_RED, MATERIAL_GREEN and MATERIAL_UV_SCALE. */
#include "vu0.h"
#include "vu0_overlay.h"

typedef unsigned long u64;
typedef float Vec[4];
typedef Vec Matrix[4];
typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
} Qword;

#include "textured_mesh_geometry.h"

extern void *Sg_PacketGetPtr(void);
extern void sceGsSyncPath(int, int);
extern void GET_PROJECTION_MATRICES(Matrix, Matrix);
extern void PROJECT_VERTICES(Vec *, Vec *, int);

#include "textured_mesh_matrix.h"

/* The STQ of one corner by its view-space normal (and its scaled position). */
#ifdef MATERIAL_POSITION_SCALE
#define CORNER_STQ(vf, k) OVL_PUT_STQ_SCROLL_POSITION(vf, p, normals[tri->normal[k]], vertices[tri->vertex[k]])
#else
#define CORNER_STQ(vf, k) OVL_PUT_STQ_SCROLL(vf, p, normals[tri->normal[k]])
#endif
/* The XYZF of one corner two quadwords after its STQ. */
#define CORNER_XYZ(vf) \
    p++; \
    p++; \
    OVL_PUT_XYZF_RAISED(vf, p); \
    p++
#define WRITE_VERTEX(vf, k) CORNER_STQ(vf, k); CORNER_XYZ(vf)

static inline void copy_qword(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

#ifndef MATERIAL_UV_ALPHA_ARGS
#define MATERIAL_UV_ALPHA_ARGS float u, int alpha, float v
#endif
void DRAW_TEXTURED_MESH(int unused, MdcHdr *mesh, Matrix model, Matrix texture, u64 tex0, MATERIAL_UV_ALPHA_ARGS)
{
    Matrix screen, camera, transform;
    Vec bias, scale;
#ifdef MATERIAL_POSITION_SCALE
    Vec positionScale;
#endif
    u32 color[4];
    Vec normal;
#ifndef DRAW_FIRST_ENTRY_ONLY
    MdcModelEntry *entries = mesh->entries;
#endif
    MdcModelEntry *entry;
    DmaChannel *ch;
    Qword *p;
    Qword *pkt;
#ifdef DRAW_FIRST_ENTRY_ONLY
    /* The first-entry variant fills the banks with j, and declares the entry table and i late, which orders their
     * spill slots as in retail. */
    int j, k, info, cnt, left;
    MdcModelEntry *entries;
    int i;
#else
    int i, j, k, info, cnt, left;
#endif
    Submesh *sub;
    Group *grp;
    Triangle *tri;
    Vec *vertices, *normals, *projected;
#ifdef MATERIAL_POSITION_SCALE
#define CAMERA camera
#else
    /* Without the position scale the camera matrix goes through a pointer spilled after the loop copies. */
    Vec *cam;
#define CAMERA cam
#endif

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    /* Upload the blend and texture registers. */
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000003;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008002ULL;
    p->d[1] = 14;
    p++;
    p->d[0] = MATERIAL_BLEND;
    p->d[1] = 0x42;
    p++;
    p->d[0] = tex0;
    p->d[1] = 6;
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
#ifndef MATERIAL_POSITION_SCALE
    cam = camera;
#endif
    color[0] = MATERIAL_RED;
    color[1] = MATERIAL_GREEN;
    color[2] = 128;
    color[3] = (int)(alpha << 7) / (int)color[2];

    /* Prefill both scratchpad banks with 20 triangle packets (GIF tag and RGBAQ). */
    for (j = 0; j < 2; j++) {
        p = (j & 1) == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000;
        p->q = 0;
        p->w[0] = 0x700000C8;
        p++;
        for (k = 19; k >= 0; k--) {
            p->q = 0;
            p->d[0] = 0x302DC00000008003ULL;
            p->d[1] = 0x412;
            copy_qword(&p[2], color);
            copy_qword(&p[5], color);
            copy_qword(&p[8], color);
            /* DEBT(ORDER): p += 10 in the steps of the tag and of each corner's colour and position. In one step gcse
             * sees fewer instructions and orders the spill slots of ovl_09397 differently. */
            p++;
            p += 2;
            p++;
            p += 2;
            p++;
            p += 2;
            p++;
        }
    }

    GET_PROJECTION_MATRICES(screen, CAMERA);
    info = 0;
    bias[0] = 1.0f;
    bias[1] = 1.0f;
    bias[2] = 1.0f;
    bias[3] = 0.0f;
    scale[0] = MATERIAL_UV_SCALE;
    scale[1] = MATERIAL_UV_SCALE;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
#ifdef MATERIAL_POSITION_SCALE
    positionScale[0] = MATERIAL_POSITION_SCALE;
    positionScale[1] = MATERIAL_POSITION_SCALE;
    positionScale[2] = 0.0f;
    positionScale[3] = 0.0f;
#endif
    cnt = 0;
    VU0_SET_I_255();
    OVL_ZERO_VF21();
    VU0_LQC2(25, 0, bias);
#ifdef MATERIAL_POSITION_SCALE
    OVL_LOAD_2(19, scale, 16, positionScale);
#else
    VU0_LQC2(19, 0, scale);
#endif
    VU0_SET_GUARD_BAND(20);
    OVL_LOAD_ROWS4(5, 6, 7, 8, texture);
    bias[0] = u;
    bias[1] = v;
    bias[2] = 100.0f;
    bias[3] = 0.0f;
    VU0_LQC2(17, 0, bias);

    pkt = (Qword *)0x70000000;
    p = (Qword *)0x70000010;
#ifdef DRAW_FIRST_ENTRY_ONLY
    entries = mesh->entries;
    for (i = 0, entry = entries; i < 1; entry++, i++) {
#else
    for (i = 0, entry = entries; i < mesh->count; entry++, i++) {
#endif
        sub = meshPart(entry);
        grp = meshGroups(sub);
        vertices = meshVertices(sub);
        normals = meshNormals(sub);
        multiply_matrix(transform, model, entry->mat);
        multiply_matrix(transform, CAMERA, transform);
        multiply_matrix(transform, screen, transform);
        VU0_LOAD_MATRIX_ROWS(transform);
#ifdef DRAW_FIRST_ENTRY_ONLY
        do {
            projected = Sg_PacketGetPtr();
            PROJECT_VERTICES(vertices, projected, sub->points);
        } while (0);
#else
        projected = Sg_PacketGetPtr();
        PROJECT_VERTICES(vertices, projected, sub->points);
#endif
        for (left = sub->faces; left > 0; left -= grp->count, grp = (Group *)tri) {
            tri = (Triangle *)(grp + 1);
            if (grp->kind == 16) {
                for (j = 0; j < grp->count; j++, tri++) {
                    ovl_triangle_normal(normal, projected[tri->vertex[0]], projected[tri->vertex[1]],
                                        projected[tri->vertex[2]]);
                    if (normal[2] > 0.0f) {
                        continue;
                    }
                    {
                        u32 clipped;

                        OVL_OFF_SCREEN(clipped);
                        if (clipped != 0) {
                            continue;
                        }
                    }
                    p++;
                    WRITE_VERTEX(22, 0);
                    WRITE_VERTEX(23, 1);
                    WRITE_VERTEX(24, 2);
                    if (++cnt >= 20) {
                        sceGsSyncPath(0, 0);
                        sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(pkt));
                        cnt = 0;
                        info ^= 1;
                        p = info == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000;
                        pkt = p;
                        p->q = 0;
                        p->w[0] = 0x700000C8;
                        p++;
                    }
                }
            }
            if (cnt != 0) {
                pkt->q = 0;
                pkt->w[0] = (cnt * 10) | 0x70000000;
                cnt = 0;
                sceGsSyncPath(0, 0);
                sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(pkt));
                info ^= 1;
                p = info == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000;
                pkt = p;
                p->q = 0;
                p->w[0] = 0x700000C8;
                p++;
            }
        }
    }
    sceGsSyncPath(0, 0);
}
