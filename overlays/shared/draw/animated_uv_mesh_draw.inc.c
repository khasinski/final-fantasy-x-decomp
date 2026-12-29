/* Textured mesh renderer whose texture coordinates follow the view-space normals: back-face and guard-band culls
 * each triangle on VU0 and streams 20-triangle GIF packets from two alternating scratchpad banks.
 * The including file defines DRAW_TEXTURED_MESH, GET_PROJECTION_MATRICES, PROJECT_VERTICES, MATERIAL_BLEND,
 * MATERIAL_RED, MATERIAL_GREEN and MATERIAL_UV_SCALE. */
#include "vu0.h"
#include "vu0_overlay.h"
#include "ffx/gs_prim.h"
#include "shared/draw/packet/gs_packet.h"

typedef float Vec[4];
typedef Vec Matrix[4];

#include "shared/draw/mesh/textured_mesh_geometry.h"

extern void GET_PROJECTION_MATRICES(Matrix, Matrix);
extern void PROJECT_VERTICES(Vec *, Vec *, int);

#include "shared/draw/mesh/textured_mesh_matrix.h"

#define PACKET_TRIANGLES 20
#define TRIANGLE_QWC 10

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
    GS_PACKET_BEGIN(p, 2);
    GS_PACKET_ADD(p, MATERIAL_BLEND, GS_REG_ALPHA_1);
    GS_PACKET_ADD(p, tex0, GS_REG_TEX0_1);
    GS_PACKET_SEND(ch);
#ifndef MATERIAL_POSITION_SCALE
    cam = camera;
#endif
    color[0] = MATERIAL_RED;
    color[1] = MATERIAL_GREEN;
    color[2] = 128;
    color[3] = (int)(alpha << 7) / (int)color[2];

    /* Prefill both scratchpad banks with 20 triangle packets (GIF tag and RGBAQ). */
    for (j = 0; j < 2; j++) {
        p = SCRATCHPAD_BANK(j & 1);
        p->q = 0;
        p->w[0] = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
        p++;
        for (k = PACKET_TRIANGLES - 1; k >= 0; k--) {
            p->q = 0;
            p->d[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(GS_PRIM_TRIANGLE, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3);
            p->d[1] = GIF_REGS3(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZF2);
            copy_qword(&p[2], color);
            copy_qword(&p[5], color);
            copy_qword(&p[8], color);
            /* DEBT(ORDER): p += 10 in the steps of the tag and of each corner's colour and position. In one step gcse
             * sees fewer instructions and orders the spill slots of effect 09397 differently. */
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

    pkt = GS_PACKET;
    p = GS_PACKET + 1;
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
                    if (++cnt >= PACKET_TRIANGLES) {
                        sceGsSyncPath(0, 0);
                        sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(pkt));
                        cnt = 0;
                        info ^= 1;
                        p = SCRATCHPAD_BANK(info);
                        pkt = p;
                        p->q = 0;
                        p->w[0] = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
                        p++;
                    }
                }
            }
            if (cnt != 0) {
                pkt->q = 0;
                pkt->w[0] = DMA_TAG_END(cnt * TRIANGLE_QWC);
                cnt = 0;
                sceGsSyncPath(0, 0);
                sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(pkt));
                info ^= 1;
                p = SCRATCHPAD_BANK(info);
                pkt = p;
                p->q = 0;
                p->w[0] = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
                p++;
            }
        }
    }
    sceGsSyncPath(0, 0);
}
