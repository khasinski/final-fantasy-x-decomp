#include "ffx/dma_channel.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_prim.h"
#include "ffx/gs_values.h"
#include "shared/draw/packet/qword.h"
/* Lit, fogged textured mesh renderer whose vertex alpha follows a set of influence spheres: back-face and
 * guard-band culls each triangle on VU0 and streams GIF packets from two alternating scratchpad banks.
 * The including file defines DRAW_INFLUENCE_MESH, DEPTH_PARAMS, PROJECT_MATRICES, LIGHT_MATRIX, PROJECT_POINTS and
 * COMPUTE_ALPHA, and PACKED_SIGNED_UV when the mesh UVs are signed 4.12 fixed point. */
#include "vu0.h"
#include "vu0_overlay.h"

typedef unsigned long u64;
typedef float Vec[4];
typedef Vec Matrix[4];

#include "shared/script/opus/lists_draw.h"
#include "shared/draw/mesh/textured_mesh_geometry.h"

typedef struct {
    Vec position, transformed;
    float radius;
    u8 extra[28];
} Influence;

extern void *Sg_PacketGetPtr(void);
extern void sceGsSyncPath(int, int);
extern void DEPTH_PARAMS(Vec, int *);
extern void PROJECT_MATRICES(Matrix, Matrix);
extern void LIGHT_MATRIX(Matrix);
extern void PROJECT_POINTS(Matrix, Vec *, Vec *, int, Vec *, Matrix, float *);
extern void COMPUTE_ALPHA(float *, Vec *, int, Influence *, int);

#include "shared/draw/mesh/textured_mesh_matrix.h"

#ifdef PACKED_SIGNED_UV
#define PACKET_TRIANGLES 20
#else
#define PACKET_TRIANGLES 40
#endif

#define TRIANGLE_QWC 10
/* The scratchpad starts with the packet for the texture and the blending; the triangles are in the two banks behind it. */
#define SETUP_PACKET SCRATCHPAD_BANK(0)
#define SETUP_QWC 16
#define TRIANGLE_BANK(bank) SCRATCHPAD_BANK_AT(bank, SETUP_QWC)

/* The four regions of the packet arena that the helpers for projection and influence fill. */
typedef struct {
    Vec projected[0x6000];
    Vec worldPoints[0x6000];
    float fog[0xC000];
    float alpha[1]; /* open end */
} InfluenceArena;

#ifdef PACKED_SIGNED_UV
/* DEBT(REG): the helpers with a repeated operand raise the face normal and color addresses to retail's s4/s3. */
#define FACE_NORMAL OVL_FACE_NORMAL_DST2
#define PUT_STQ(vf, k) OVL_PUT_STQ_S16(vf, p, tri->uv[k])
#define PUT_COLOR(normal) OVL_PUT_LIT_RGBA_COLOR2(p, normal, color)
#else
#define FACE_NORMAL OVL_FACE_NORMAL
#define PUT_STQ(vf, k) \
    st[0] = tri->uv[k][0] * scale; \
    st[1] = tri->uv[k][1] * scale; \
    OVL_PUT_STQ(vf, p, st)
#define PUT_COLOR(normal) OVL_PUT_LIT_RGBA(p, normal, color)
#endif
#define PUT_XYZF(vf, f) OVL_PUT_XYZF_FOG(vf, p, f)

/* One corner: STQ, the base color with its influence alpha lit by the normal, XYZF with the fog of the vertex. */
#define WRITE_VERTEX(vf, k) \
    PUT_STQ(vf, k); \
    p++; \
    color[3] = alpha[tri->vertex[k]]; \
    PUT_COLOR(normals[tri->normal[k]]); \
    p++; \
    PUT_XYZF(vf, fog[tri->vertex[k]]); \
    p++

static inline void face_normal(float *normal, const float *a, const float *b, const float *c)
{
    FACE_NORMAL(normal, a, b, c);
}

/* One influence centre into object space; the inlined call keeps its own copy of the source. */
static inline void apply_influence(float *dst, float *src, float *m)
{
    OVL_XFORM_POINT_VF26(dst, src, m);
}

void DRAW_INFLUENCE_MESH(struct Chr *chr, MdcHdr *mesh, Matrix model, Matrix normalMatrix, Matrix light,
                         Influence *influences, int count)
{
    Matrix screen, camera, transform, object, lighting;
    Vec st, color, depth;
    int fogColor[4];
    Vec normal;
    MdcModelEntry *entry;
    DmaChannel *ch;
    Qword *p;
    Qword *pkt;
    int i, j, k, cnt, next;
#ifndef PACKED_SIGNED_UV
    float scale;
#endif
    Submesh *sub;
    Group *grp;
    Triangle *tri;
    Vec *vertices, *normals, *projected, *worldPoints;
    float *alpha, *fog;
    int left, info;
    int n;

    sceGsSyncPath(0, 0);
    Ch_TextureLoadImage(chr, -1);
    Ch_TextureLoadClut(chr, -1);
    sceGsSyncPath(0, 0);
    DEPTH_PARAMS(depth, fogColor);
#ifdef PACKED_SIGNED_UV
    sceGsSyncPath(0, 0);
#endif
    ch = sceDmaGetChan(2);

    /* Fog and test registers. */
    p = SETUP_PACKET;
    p->q = 0;
    p->w[0] = DMA_TAG_END(6);
    p++;
    p->q = 0;
    p->d[0] = SCE_GIF_SET_TAG(5, 1, 0, 0, 0, 1);
    p->d[1] = GIF_REG_AD;
    p++;
    p->d[0] = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 3);
    p->d[1] = GS_REG_TEST_1;
    p++;
    p->d[0] = SCE_GS_SET_TEX1(1, 0, 1, 0, 0, 0, 0);
    p->d[1] = GS_REG_TEX1_1;
    p++;
    p->d[0] = SCE_GS_SET_ZBUF(0x108, SCE_GS_PSMZ24, 0);
    p->d[1] = GS_REG_ZBUF_1;
    p++;
    p->d[0] = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
    p->d[1] = GS_REG_CLAMP_1;
    p++;
    p->d[0] = SCE_GS_SET_FOGCOL(fogColor[0], fogColor[1], fogColor[2]);
    p->d[1] = GS_REG_FOGCOL;
    sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(SETUP_PACKET));
    sceGsSyncPath(0, 0);

    /* Setup packet: the TEX0 and ALPHA registers follow per group. */
    p = SETUP_PACKET;
    p->q = 0;
    p->w[0] = DMA_TAG_END(3);
    p++;
    p->q = 0;
    p->d[0] = SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1);
    p->d[1] = GIF_REG_AD;

    /* Prefill both scratchpad banks with the triangle GIF tags. */
    for (j = 0; j < 2; j = next) {
        next = j + 1;
        p = TRIANGLE_BANK(j & 1);
        p++;
        for (k = PACKET_TRIANGLES - 1; k >= 0; k--) {
            p->q = 0;
            p->d[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(GS_PRIM_TRIANGLE, 1, 1, 1, 1, 0, 0, 0, 0), 0, 3);
            p->d[1] = GIF_REGS3(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZF2);
            p += TRIANGLE_QWC;
        }
    }

#ifndef PACKED_SIGNED_UV
    scale = 1.0f / 4096.0f;
#endif
    PROJECT_MATRICES(screen, camera);
    LIGHT_MATRIX(lighting);
    st[2] = 1.0f;
    st[3] = 0.0f;
    color[0] = 128.0f;
    color[1] = 128.0f;
    color[2] = 128.0f;
    color[3] = 128.0f;
    VU0_SET_I_255();
    VU0_LQC2(25, 0, depth);
    VU0_SET_GUARD_BAND(20);
    OVL_ZERO_VF21();
    OVL_LOAD_ROWS4(13, 14, 15, 16, light);

    p = TRIANGLE_BANK(0);
    p->q = 0;
    p->w[0] = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
    projected = Sg_PacketGetPtr();
    pkt = TRIANGLE_BANK(0);
    p = TRIANGLE_BANK(0) + 1;
    worldPoints = ((InfluenceArena *)Sg_PacketGetPtr())->worldPoints;
    info = 0;
    cnt = 0;
    fog = ((InfluenceArena *)Sg_PacketGetPtr())->fog;
    alpha = ((InfluenceArena *)Sg_PacketGetPtr())->alpha;
    for (n = 0, entry = mesh->entries; n < mesh->count; entry++, n++) {
        sub = meshPart(entry);
        grp = meshGroups(sub);
        vertices = meshVertices(sub);
        normals = meshNormals(sub);
        multiply_matrix(object, model, entry->mat);
        multiply_matrix(transform, camera, object);
        multiply_matrix(transform, screen, transform);
        VU0_LOAD_MATRIX_ROWS(transform);
        PROJECT_POINTS(transform, vertices, projected, sub->points, worldPoints, object, fog);
        multiply_matrix(transform, normalMatrix, entry->mat);
        multiply_matrix(transform, lighting, transform);
        OVL_LOAD_ROWS3(9, 10, 11, transform);
        for (j = 0; j < count; j++) {
            apply_influence(influences[j].transformed, influences[j].position, (float *)object);
        }
        COMPUTE_ALPHA(alpha, worldPoints, sub->points, influences, count);
        for (left = sub->faces; left > 0; left -= grp->count, grp = (Group *)tri) {
            {
                Qword *q = SETUP_PACKET + 2;
                q->d[0] = ((u64)grp->tex0[1] << 32) | grp->tex0[0];
                q->d[1] = GS_REG_TEX0_1;
                q = SETUP_PACKET + 3;
                q->d[0] = ((u64)grp->alpha[1] << 32) | grp->alpha[0];
                q->d[1] = GS_REG_ALPHA_1;
            }
            tri = (Triangle *)(grp + 1);
            sceGsSyncPath(0, 0);
            sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(SETUP_PACKET));
            if (grp->kind == 16) {
                for (j = 0; j < grp->count; j++, tri++) {
                    face_normal(normal, projected[tri->vertex[0]], projected[tri->vertex[1]],
                                  projected[tri->vertex[2]]);
                    if (normal[2] >= 0.0f) {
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
                        p = TRIANGLE_BANK(info);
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
                p = TRIANGLE_BANK(info);
                pkt = p;
                p->q = 0;
                p->w[0] = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
                p++;
            }
        }
    }
    sceGsSyncPath(0, 0);
}
