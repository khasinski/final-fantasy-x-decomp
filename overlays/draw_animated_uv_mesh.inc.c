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
extern void func_002DA610(int, int);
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
    p += 2; \
    OVL_PUT_XYZF_RAISED(vf, p); \
    p++
#define WRITE_VERTEX(vf, k) CORNER_STQ(vf, k); CORNER_XYZ(vf)

static inline void copy_qword(void *dst, void *src)
{
    /* DEBT(ORDER): Keep lq/sq split so ee-gcc preserves spill slots at 300(sp)/304(sp) in ovl_09397_textured_mesh (merging shifts them to 288(sp)/304(sp)). */
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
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
    int j, k, info, cnt, left, next;
    MdcModelEntry *entries;
    int i;
#else
    int bank = 0;
    int i, j, k, info, cnt, left, next;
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

    func_002DA610(0, 0);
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
    func_002DA610(0, 0);
#ifndef MATERIAL_POSITION_SCALE
    cam = camera;
#endif
    color[0] = MATERIAL_RED;
    color[1] = MATERIAL_GREEN;
    color[2] = 128;
    color[3] = (int)(alpha << 7) / (int)color[2];

    /* Prefill both scratchpad banks with 20 triangle packets (GIF tag and RGBAQ). */
#ifdef DRAW_FIRST_ENTRY_ONLY
    for (j = 0; j < 2; j = next) {
        next = j + 1;
        p = (j & 1) == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000;
#else
    for (; bank < 2; bank = next) {
        next = bank + 1;
        p = (bank & 1) == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000;
#endif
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
            p += 10;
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
    VU0_LQC2(19, 0, scale);
#ifdef MATERIAL_POSITION_SCALE
    /* DEBT(REG): the repeated operand raises the pointer's allocation priority so the bias, position-scale and
     * scale pointers land in the callee-saved registers retail uses. */
    VU0_LQC2_IN1(16, positionScale, positionScale); /* DEBT(ORDER) */
#endif
    VU0_SET_GUARD_BAND(20);
    OVL_LOAD_ROWS4(5, 6, 7, 8, texture);
    bias[0] = u;
    bias[1] = v;
    bias[2] = 100.0f;
    bias[3] = 0.0f;
#ifdef MATERIAL_POSITION_SCALE
    /* DEBT(REG): see the position-scale load above. */
    VU0_LQC2_IN1(17, bias, bias);
#else
    VU0_LQC2(17, 0, bias);
#endif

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
                    /* DEBT(ORDER): projected[tri->vertex[k]] flips addu operands due to sll canonicalization */
                    OVL_FACE_NORMAL(normal, tri->vertex[0] * 16 + (uptr)projected,
                                tri->vertex[1] * 16 + (uptr)projected, tri->vertex[2] * 16 + (uptr)projected);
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
#ifdef DRAW_FIRST_ENTRY_ONLY
                    /* DEBT(REG): the loop scope weights the last corners' pointer uses so j, the normals and
                     * the vertices get retail's registers. */
                    CORNER_STQ(23, 1);
                    do {
                        CORNER_XYZ(23);
                        WRITE_VERTEX(24, 2);
                    } while (0);
#else
                    WRITE_VERTEX(23, 1);
                    WRITE_VERTEX(24, 2);
#endif
                    if (++cnt >= 20) {
                        func_002DA610(0, 0);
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
                func_002DA610(0, 0);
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
    func_002DA610(0, 0);
}
