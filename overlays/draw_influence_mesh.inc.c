#include "ffx/dma_channel.h"
/* Lit, fogged textured mesh renderer whose vertex alpha follows a set of influence spheres: back-face and
 * guard-band culls each triangle on VU0 and streams GIF packets from two alternating scratchpad banks.
 * The including file defines DRAW_INFLUENCE_MESH, DEPTH_PARAMS, PROJECT_MATRICES, LIGHT_MATRIX, PROJECT_POINTS and
 * COMPUTE_ALPHA, and PACKED_SIGNED_UV when the mesh UVs are signed 4.12 fixed point. */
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

#include "p1_overlay.h"
#include "textured_mesh_geometry.h"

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

#include "textured_mesh_matrix.h"

#ifdef PACKED_SIGNED_UV
#define TRIANGLES_PER_BANK 20
#else
#define TRIANGLES_PER_BANK 40
#endif

#ifdef PACKED_SIGNED_UV
/* DEBT(REG): the helpers with a repeated operand raise the face normal and color addresses to retail's s4/s3. */
#define FACE_NORMAL OVL_FACE_NORMAL_DST2
#define PUT_STQ(vf, k) OVL_PUT_STQ_S16(vf, p, tri->uv[k])
#define PUT_COLOR(normal) OVL_PUT_LIT_RGBA_COLOR2(p, normal, color)
#define PUT_XYZF(vf, f) OVL_PUT_XYZF_FOG(vf, p, f)
#else
/* DEBT(ORDER): the float-UV build stores each corner in its own asm statement; the extra statements
 * resize GCSE's hash table so the stack addresses spill in retail's slot order. */
#define FACE_NORMAL OVL_FACE_NORMAL
#define PUT_STQ(vf, k) \
    st[0] = tri->uv[k][0] * scale; \
    st[1] = tri->uv[k][1] * scale; \
    OVL_LOAD_STQ_VF31(vf, st); \
    VU0_SQC2(31, 0, p)
#define PUT_COLOR(normal) \
    OVL_LIT_RGBA_VF31(p, normal, color); \
    VU0_SQC2(31, 0, p)
#define PUT_XYZF(vf, f) \
    OVL_SET_CORNER_FOG(vf, f); \
    OVL_PUT_XYZF(vf, p)
#endif

/* One corner: STQ, the base color with its influence alpha lit by the normal, XYZF with the fog of the vertex. */
#define WRITE_VERTEX(vf, k) \
    PUT_STQ(vf, k); \
    p++; \
    color[3] = alpha[tri->vertex[k]]; \
    PUT_COLOR(normals[tri->normal[k]]); \
    p++; \
    PUT_XYZF(vf, fog[tri->vertex[k]]); \
    p++

/* One influence centre into object space; the inlined call keeps its own copy of the source. */
static inline void apply_influence(float *dst, float *src, float *m)
{
    OVL_XFORM_POINT_VF26(dst, src, m);
}

void DRAW_INFLUENCE_MESH(P1Chr *chr, MdcHdr *mesh, Matrix model, Matrix normalMatrix, Matrix light,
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
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000006;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008005ULL;
    p->d[1] = 14;
    p++;
    p->d[0] = 0x7000D;
    p->d[1] = 71;
    p++;
    p->d[0] = 33;
    p->d[1] = 20;
    p++;
    p->d[0] = 0x31000108;
    p->d[1] = 78;
    p++;
    p->d[0] = 5;
    p->d[1] = 8;
    p++;
    p->d[0] = (long)fogColor[0] | ((long)fogColor[1] << 8) | ((long)fogColor[2] << 16);
    p->d[1] = 61;
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    /* Setup packet: the TEX0 and ALPHA registers follow per group. */
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000003;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008002ULL;
    p->d[1] = 14;

    /* Prefill both scratchpad banks with the triangle GIF tags. */
    for (j = 0; j < 2; j = next) {
        next = j + 1;
        p = (j & 1) == 0 ? (Qword *)0x70000100 : (Qword *)0x70002100;
        p++;
        for (k = TRIANGLES_PER_BANK - 1; k >= 0; k--) {
            p->q = 0;
            p->d[0] = 0x303DC00000008003ULL;
            p->d[1] = 0x412;
            p += 10;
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
    {
        /* DEBT(REG): retail builds I = 255.0f in a3. */
        register u32 unit __asm__("$7");

        /* DEBT(ORDER): keeps the lui after the vector stores. */
        OVL_LUI_255(unit);
        OVL_SET_I(unit);
    }
    VU0_LQC2(25, 0, depth);
    VU0_SET_GUARD_BAND(20);
    OVL_ZERO_VF21();
    OVL_LOAD_ROWS4(13, 14, 15, 16, light);

    p = (Qword *)0x70000100;
    p->q = 0;
    p->w[0] = 0x70000000 | (TRIANGLES_PER_BANK * 10);
    /* The projection and influence helpers share four regions of the packet arena. */
    projected = Sg_PacketGetPtr();
    pkt = (Qword *)0x70000100;
    p = (Qword *)0x70000110;
    worldPoints = (Vec *)((u8 *)Sg_PacketGetPtr() + 0x60000);
    info = 0;
    cnt = 0;
    fog = (float *)((u8 *)Sg_PacketGetPtr() + 0xC0000);
    alpha = (float *)((u8 *)Sg_PacketGetPtr() + 0xF0000);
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
                Qword *q = (Qword *)0x70000020;
                q->d[0] = ((u64)grp->tex0[1] << 32) | grp->tex0[0];
                q->d[1] = 6;
                q = (Qword *)0x70000030;
                q->d[0] = ((u64)grp->alpha[1] << 32) | grp->alpha[0];
                q->d[1] = 0x42;
            }
            tri = (Triangle *)(grp + 1);
            sceGsSyncPath(0, 0);
            sceDmaSend(ch, (void *)0xF0000000U);
            if (grp->kind == 16) {
                for (j = 0; j < grp->count; j++, tri++) {
                    /* DEBT(ORDER): projected[tri->vertex[k]] flips addu operands due to sll canonicalization */
                    FACE_NORMAL(normal, tri->vertex[0] * 16 + (uptr)projected,
                                tri->vertex[1] * 16 + (uptr)projected, tri->vertex[2] * 16 + (uptr)projected);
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
                    if (++cnt >= TRIANGLES_PER_BANK) {
                        sceGsSyncPath(0, 0);
                        sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(pkt));
                        cnt = 0;
                        info ^= 1;
                        p = info == 0 ? (Qword *)0x70000100 : (Qword *)0x70002100;
                        pkt = p;
                        p->q = 0;
                        p->w[0] = 0x70000000 | (TRIANGLES_PER_BANK * 10);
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
                p = info == 0 ? (Qword *)0x70000100 : (Qword *)0x70002100;
                pkt = p;
                p->q = 0;
                p->w[0] = 0x70000000 | (TRIANGLES_PER_BANK * 10);
                p++;
            }
        }
    }
    sceGsSyncPath(0, 0);
}
