#include "ffx/dma_channel.h"
/* Three-pass shard renderer: back-face and guard-band culls each OMD type-3 triangle on VU0 and streams ten-triangle
 * GIF packets from two alternating scratchpad banks. Each triangle packet carries a pass with the mesh UVs, a pass
 * with the overlay mesh UVs shifted by (u, v), and a pass whose texture coordinates follow the view-space normals.
 * The including file defines DRAW_SHARD, GET_PROJECTION_MATRICES, GET_FOG_VECTORS and PROJECT_VERTICES. */
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"
#include "ffx/yi_image.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_prim.h"
#include "ffx/gs_values.h"

typedef float ShardVec[4] __attribute__((aligned(16)));
typedef ShardVec ShardMatrix[4];

/* OMD type 3 uses a 40-byte per-triangle record after the 16-byte primitive header. */
typedef struct {
    u8 colors[12];
    u16 vertex[3];
    u16 pad12;
    s16 uv[3][2];
    u16 normal[3];
    u16 pad26;
} ShardTriangle;

extern void *Sg_PacketGetPtr(void);
extern void GET_PROJECTION_MATRICES(ShardMatrix, ShardMatrix);
extern void GET_FOG_VECTORS(ShardVec, s32 *);
extern void PROJECT_VERTICES(void *, void *, void *, int);

#include "shared/draw/mesh/textured_mesh_matrix.h"

#define PACKET_TRIANGLES 10
#define TRIANGLE_QWC 34

/* The packet arena: the projected corners and, behind them, their depths. */
typedef struct {
    ShardVec projected[0x8000];
    float depth[1]; /* open end */
} ShardArena;

/* One corner of all three passes: STQ from the mesh UV, from the shifted overlay UV and from the normal, then XYZF. */
#define WRITE_VERTEX(vf, k) \
    OVL_PUT_STQ_S16(vf, p, tri->uv[k]); \
    OVL_PUT_STQ_S16_SHIFTED(vf, p, overlay->uv[k]); \
    OVL_PUT_STQ_NORMAL_S16(vf, p, normals[tri->normal[k]]); \
    p += 2; \
    OVL_PUT_XYZF_3(vf, p, depth[tri->vertex[k]])

/* DEBT(REG): retail copies every colour quadword through a3. */
static inline void copy_qword(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void DRAW_SHARD(OmdH *mesh, OmdH *overlayMesh, ShardMatrix model, ShardMatrix normalMatrix, u64 secondTexture,
                u64 thirdTexture, int firstAlpha, int secondAlpha, int thirdAlpha, int tint, float u, float v)
{
    ShardMatrix screen, camera, transform;
    ShardVec bias, scale, shift, fogParameters;
    s32 fogColor[4];
    Qword colors[3];
    ShardVec normal;
    DmaChannel *ch;
    s16(*normals)[3];
    Qword *p, *q, *r, *pkt;
    OmdPrimH *group, *otherGroup;
    ShardTriangle *tri, *overlay;
    ShardVec *projected;
    float *depth;
    void *vertices;
    u64 tex;
    int k, left, next, used, info;
    int i = 0;

    sceGsSyncPath(0, 0);
    colors[0].ui32[0] = 128;
    colors[0].ui32[1] = 128;
    colors[0].ui32[2] = 128;
    colors[0].ui32[3] = (int)(firstAlpha << 7) / (int)colors[0].ui32[2];
    colors[1].ui32[0] = tint + 64;
    colors[1].ui32[1] = 64;
    colors[1].ui32[2] = 128;
    colors[1].ui32[3] = (int)(secondAlpha << 7) / (int)colors[1].ui32[2];
    colors[2].ui32[0] = 128;
    colors[2].ui32[1] = 128;
    colors[2].ui32[2] = 128;
    colors[2].ui32[3] = (int)(thirdAlpha << 7) / (int)colors[2].ui32[2];

    /* Prefill both scratchpad banks with ten triangle packets (GIF tag, ALPHA, TEX0 and RGBAQ of all passes). */
    for (; i < 2; i = next) {
        next = i + 1;
        p = SCRATCHPAD_BANK(i & 1);
        p->ul128 = 0;
        p->ui32[0] = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
        p++;
        for (k = PACKET_TRIANGLES - 1; k >= 0; k--) {
            q = p + 12;
            r = p + 23;
            p->ul128 = 0;
            p->ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(GS_PRIM_TRIANGLE, 1, 1, 0, 1, 0, 0, 0, 0), 0, 11);
            p->ul64[1] = GIF_REGS2(GIF_REG_AD, GIF_REG_TEX0_1) | (GIF_REGS_TRIANGLE(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZF2) << 8);
            p++;
            p->ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 128);
            p->ul64[1] = GS_REG_ALPHA_1;
            p++;
            copy_qword(&p[2], &colors[0]);
            copy_qword(&p[5], &colors[0]);
            copy_qword(&p[8], &colors[0]);
            q->ul64[0] = SCE_GS_SET_ALPHA(0, 2, 0, 1, 128);
            q->ul64[1] = GS_REG_ALPHA_1;
            q++;
            q->ul64[0] = secondTexture;
            q++;
            copy_qword(&q[1], &colors[1]);
            copy_qword(&q[4], &colors[1]);
            copy_qword(&q[7], &colors[1]);
            r->ul64[0] = SCE_GS_SET_ALPHA(0, 2, 0, 1, 128);
            r->ul64[1] = GS_REG_ALPHA_1;
            r++;
            r->ul64[0] = thirdTexture;
            r++;
            copy_qword(&r[1], &colors[2]);
            copy_qword(&r[4], &colors[2]);
            copy_qword(&r[7], &colors[2]);
            p = r + 9;
        }
    }

    info = 0;
    ch = sceDmaGetChan(2);
    used = 0;
    GET_PROJECTION_MATRICES(screen, camera);
    GET_FOG_VECTORS(fogParameters, fogColor);
    bias[0] = 1.0f;
    bias[1] = 1.0f;
    bias[2] = 1.0f;
    bias[3] = 0.0f;
    scale[0] = 0.5f;
    scale[1] = 0.5f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    shift[0] = u;
    shift[1] = v;
    shift[2] = 0.0f;
    shift[3] = 0.0f;
    VU0_SET_I_255();
    OVL_ZERO_VF21_LOAD_3(25, bias, 12, scale, 19, shift);
    VU0_LQC2(17, 0, fogParameters);
    VU0_SET_GUARD_BAND(20);
    OVL_LOAD_ROWS4(5, 6, 7, 8, normalMatrix);

    pkt = SCRATCHPAD_BANK(0);
    p = SCRATCHPAD_BANK(0) + 1;
    group = (OmdPrimH *)((u8 *)mesh + mesh->pa);
    vertices = (u8 *)mesh + mesh->va;
    normals = (s16(*)[3])((u8 *)mesh + mesh->na);
    otherGroup = (OmdPrimH *)((u8 *)overlayMesh + overlayMesh->pa);
    multiply_matrix(transform, camera, model);
    multiply_matrix(transform, screen, transform);
    VU0_LOAD_MATRIX_ROWS(transform);
    projected = Sg_PacketGetPtr();
    depth = ((ShardArena *)Sg_PacketGetPtr())->depth;
    PROJECT_VERTICES(vertices, projected, depth, mesh->vc);
    for (left = mesh->pc; left > 0; left -= group->pc, group = (OmdPrimH *)tri) {
        tex = ((u64)group->tex0.words[1] << 32) | group->tex0.words[0];
        tri = (ShardTriangle *)(group + 1);
        overlay = (ShardTriangle *)(otherGroup + 1);
        if (group->ptype == OMD_GT3L) {
            for (i = 0; i < group->pc; i++, tri++, overlay++) {
                u32 clipped;

                ovl_triangle_normal(normal, projected[tri->vertex[0]], projected[tri->vertex[1]],
                                    projected[tri->vertex[2]]);
                if (normal[2] < 0.0f) {
                    continue;
                }
                OVL_OFF_SCREEN(clipped);
                if (clipped != 0) {
                    continue;
                }
                p += 2;
                p->ul64[0] = tex;
                p++;
                WRITE_VERTEX(22, 0);
                p++;
                WRITE_VERTEX(23, 1);
                p++;
                WRITE_VERTEX(24, 2);
                p += 23;
                if (++used >= PACKET_TRIANGLES) {
                    sceGsSyncPath(0, 0);
                    sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(pkt));
                    used = 0;
                    info ^= 1;
                    p = SCRATCHPAD_BANK(info);
                    pkt = p;
                    p->ul128 = 0;
                    p->ui32[0] = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
                    p++;
                }
            }
        }
        if (used != 0) {
            pkt->ul128 = 0;
            pkt->ui32[0] = DMA_TAG_END(used * TRIANGLE_QWC);
            used = 0;
            sceGsSyncPath(0, 0);
            sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(pkt));
            info ^= 1;
            p = SCRATCHPAD_BANK(info);
            pkt = p;
            p->ul128 = 0;
            p->ui32[0] = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
            p++;
        }
        otherGroup = (OmdPrimH *)overlay;
    }
    sceGsSyncPath(0, 0);
}
