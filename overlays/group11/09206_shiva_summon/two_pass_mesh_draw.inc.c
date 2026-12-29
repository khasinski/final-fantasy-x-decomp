/* Two-pass lit textured mesh renderer: back-face (by winding) and guard-band culls each triangle on VU0 and streams
 * 20-triangle GIF packets from two alternating scratchpad banks. Each triangle packet carries a lit pass with the
 * mesh UVs and a second pass whose texture coordinates follow the view-space normals.
 * The including file defines DRAW_TWO_PASS_MESH, TEXTURE_TABLE, GET_PROJECTION_MATRICES, LIGHT_MATRIX and
 * PROJECT_VERTICES. */
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"
#include "shared/color/color_modulate.h"
#include "ffx/oef2.h"
#include "ffx/gs_prim.h"
#include "shared/draw/packet/gs_packet.h"

typedef float Vec[4];
typedef Vec Matrix[4];

#include "shared/draw/mesh/textured_mesh_geometry.h"

extern struct Oef2Hdr TEXTURE_TABLE;
extern void GET_PROJECTION_MATRICES(Matrix, Matrix);
extern void LIGHT_MATRIX(Matrix);
extern void PROJECT_VERTICES(Vec *, Vec *, int);

#include "shared/draw/mesh/textured_mesh_matrix.h"

#define PACKET_TRIANGLES 20
#define TRIANGLE_QWC 23

/* One corner: STQ, RGBA and XYZF of the lit pass at p, STQ and XYZF of the pass with the texture by normal at q. */
#define WRITE_VERTEX(vf, k) \
    OVL_PUT_STQ_S16(vf, p, tri->uv[k]); \
    p++; \
    OVL_PUT_STQ_NORMAL(vf, q, normals[tri->normal[k]]); \
    q += 2; \
    OVL_PUT_LIT_COLOR(p); \
    p->w[3] = litAlpha; \
    p++; \
    OVL_PUT_XYZF_2(vf, p, q); \
    q++; \
    p++

/* Face normal of the projected triangle (corners stay in vf22..vf24); returns its z. */
static inline float face_z(Vec normal, Triangle *tri, Vec *projected)
{
    ovl_triangle_normal(normal, projected[tri->vertex[0]], projected[tri->vertex[1]],
                        projected[tri->vertex[2]]);
    return normal[2];
}

static inline void copy_qword(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void DRAW_TWO_PASS_MESH(int unused, MdcHdr *mesh, Matrix model, Matrix normalMatrix, Matrix light, Matrix texture,
                        int litAlpha, int secondAlpha, int winding)
{
    Matrix screen, camera, transform, lighting;
    Vec neutral, bias, scale;
    u32 color[4];
    Vec normal;
    MdcModelEntry *entry;
    DmaChannel *ch;
    Vec *normals;
    Qword *p;
    Qword *q;
    Qword *pkt;
    u64 tex;
    int i, j, k, info, cnt, left;
    Submesh *sub;
    Group *grp;
    Triangle *tri;
    Vec *vertices, *projected;

    sceGsSyncPath(0, 0);
    color[0] = 128;
    color[1] = 128;
    color[2] = 128;
    color[3] = (int)(secondAlpha << 7) / (int)color[2];
    tex = *(u64 *)op_oef2_a_get(&TEXTURE_TABLE, OEF2_TABLE_TEXTURES, 14);

    /* Prefill both scratchpad banks with 20 triangle packets (GIF tag, ALPHA, TEX0 and RGBAQ). */
    for (j = 0; j < 2; j++) {
        p = SCRATCHPAD_BANK(j & 1);
        p->q = 0;
        p->w[0] = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
        p++;
        for (k = PACKET_TRIANGLES - 1; k >= 0; k--) {
            p->q = 0;
            p->d[0] = SCE_GIF_SET_TAG(2, 1, 1, SCE_GS_SET_PRIM(GS_PRIM_TRIANGLE, 1, 1, 0, 1, 0, 0, 0, 0), 0, 11);
            p->d[1] = GIF_REGS2(GIF_REG_AD, GIF_REG_TEX0_1) | (GIF_REGS_TRIANGLE(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZF2) << 8);
            q = p + 12;
            p++;
            p->d[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 128);
            p->d[1] = GS_REG_ALPHA_1;
            q->d[0] = SCE_GS_SET_ALPHA(0, 2, 0, 1, 128);
            q->d[1] = GS_REG_ALPHA_1;
            q++;
            q->d[0] = tex;
            q++;
            copy_qword(&q[1], color);
            copy_qword(&q[4], color);
            copy_qword(&q[7], color);
            p = q + 9;
        }
    }

    info = 0;
    ch = sceDmaGetChan(2);
    cnt = 0;
    GET_PROJECTION_MATRICES(screen, camera);
    LIGHT_MATRIX(lighting);
    litAlpha = modulate(128, litAlpha, 128);
    bias[0] = 1.0f;
    bias[1] = 1.0f;
    bias[2] = 1.0f;
    bias[3] = 0.0f;
    scale[0] = 0.5f;
    scale[1] = 0.5f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    VU0_SET_I_255();
    OVL_ZERO_VF21();
    OVL_LOAD_2(25, bias, 12, scale);
    VU0_SET_GUARD_BAND(20);
    OVL_LOAD_ROWS4(5, 6, 7, 8, texture);
    OVL_LOAD_ROWS4(13, 14, 15, 16, light);
    neutral[0] = 128.0f;
    neutral[1] = 128.0f;
    neutral[2] = 128.0f;
    neutral[3] = 128.0f;
    VU0_LQC2(19, 0, neutral);

    pkt = GS_PACKET;
    p = GS_PACKET + 1;
    for (i = 0, entry = mesh->entries; i < mesh->count; entry++, i++) {
        sub = meshPart(entry);
        grp = meshGroups(sub);
        vertices = meshVertices(sub);
        normals = meshNormals(sub);
        multiply_matrix(transform, model, entry->mat);
        multiply_matrix(transform, camera, transform);
        multiply_matrix(transform, screen, transform);
        VU0_LOAD_MATRIX_ROWS(transform);
        projected = Sg_PacketGetPtr();
        PROJECT_VERTICES(vertices, projected, sub->points);
        multiply_matrix(transform, normalMatrix, entry->mat);
        multiply_matrix(transform, lighting, transform);
        OVL_LOAD_ROWS3(9, 10, 11, transform);
        for (left = sub->faces; left > 0; left -= grp->count, grp = (Group *)tri) {
            tex = ((u64)grp->tex0[1] << 32) | grp->tex0[0];
            tri = (Triangle *)(grp + 1);
            if (grp->kind == 16) {
                for (j = 0; j < grp->count; j++, tri++) {
                    if (winding == 1 ? face_z(normal, tri, projected) > 0.0f
                                     : face_z(normal, tri, projected) < 0.0f) {
                        continue;
                    }
                    {
                        u32 clipped;

                        OVL_OFF_SCREEN(clipped);
                        if (clipped != 0) {
                            continue;
                        }
                    }
                    p += 2;
                    p->d[0] = tex;
                    p++;
                    q = p + 11;
                    WRITE_VERTEX(22, 0);
                    WRITE_VERTEX(23, 1);
                    WRITE_VERTEX(24, 2);
                    p = q;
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
