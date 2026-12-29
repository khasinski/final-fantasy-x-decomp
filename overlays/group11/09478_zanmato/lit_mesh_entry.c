/* Lit textured mesh renderer for one model part: loads the character's textures, back-face and guard-band culls
 * each triangle on VU0 and streams 20-triangle GIF packets from two alternating scratchpad banks. */
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

typedef float Vec[4];
typedef Vec Matrix[4];

#include "shared/script/opus/lists_draw.h"
#include "shared/draw/mesh/textured_mesh_geometry.h"

extern void *Sg_PacketGetPtr(void);
extern void effect_copy_screen_camera_mtx(Matrix, Matrix);
extern void effect_get_light_dir_mtx(Matrix);
extern void vu0_project_points(Vec *, Vec *, int);

#include "shared/draw/mesh/textured_mesh_matrix.h"

#include "shared/color/color_modulate.h"
#include "ffx/gs_prim.h"
#include "shared/draw/packet/gs_packet.h"

#define PACKET_TRIANGLES 20
#define TRIANGLE_QWC 10
#define SETUP_QWC 16             /* the setup packet stands before the first bank */
#define TRIANGLE_BANK(bank) SCRATCHPAD_BANK_AT(bank, SETUP_QWC)

#define WRITE_VERTEX(vf, k) \
    st[0] = tri->uv[k][0] * scale; \
    st[1] = tri->uv[k][1] * scale; \
    OVL_PUT_STQ(vf, p, st); \
    p++; \
    OVL_PUT_LIT_COLOR_NORMAL(p, normals[tri->normal[k]]); \
    p->w[3] = opacity; \
    p++; \
    OVL_PUT_XYZ(vf, p); \
    p++

void mesh_draw_lit_entry(struct Chr *chr, Entry *entry, Matrix model, Matrix normalMatrix, Matrix light, int alpha)
{
    Matrix screen, camera, transform, lighting;
    Vec st, color;
    Vec normal;
    DmaChannel *ch;
    Qword *p;
    Qword *pkt;
    float scale;
    int opacity;
    int bank = 0;
    int j, k, left, info, cnt, next;
    Submesh *sub;
    Group *grp;
    Triangle *tri;
    Vec *vertices, *normals, *projected;

    Ch_TextureSetImageBase(chr, -1, 15360);
    Ch_TextureSetClutBase(chr, -1, 12000);
    Ch_TextureLoadImage(chr, -1);
    Ch_TextureLoadClut(chr, -1);

    /* Setup packet: the TEX0 and ALPHA registers follow per group. */
    p = GS_PACKET;
    p->q = 0;
    p->w[0] = DMA_TAG_END(3);
    p++;
    p->q = 0;
    p->d[0] = SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1);
    p->d[1] = GIF_REG_AD;

    /* Prefill both scratchpad banks with 20 triangle GIF tags. */
    for (; bank < 2; bank = next) {
        next = bank + 1;
        p = TRIANGLE_BANK(bank & 1);
        p->q = 0;
        p->w[0] = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
        p++;
        for (k = PACKET_TRIANGLES - 1; k >= 0; k--) {
            p->q = 0;
            p->d[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(GS_PRIM_TRIANGLE, 1, 1, 0, 0, 0, 0, 0, 0), 0, 3);
            p->d[1] = GIF_REGS3(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZ2);
            p += TRIANGLE_QWC;
        }
    }

    scale = 1.0f / 4096.0f;
    ch = sceDmaGetChan(2);
    info = 0;
    cnt = 0;
    effect_copy_screen_camera_mtx(screen, camera);
    effect_get_light_dir_mtx(lighting);
    opacity = modulate(128, alpha, 128);
    st[2] = 1.0f;
    st[3] = 0.0f;
    VU0_SET_I_255();
    VU0_SET_GUARD_BAND(20);
    OVL_ZERO_VF21();
    OVL_LOAD_ROWS4(13, 14, 15, 16, light);
    color[0] = 128.0f;
    color[1] = 128.0f;
    color[2] = 128.0f;
    color[3] = 128.0f;
    VU0_LQC2(19, 0, color);

    pkt = TRIANGLE_BANK(0);
    p = TRIANGLE_BANK(0) + 1;
    sub = entry->submesh;
    grp = meshGroups(sub);
    vertices = meshVertices(sub);
    normals = meshNormals(sub);
    multiply_matrix(transform, model, *entry->matrix);
    multiply_matrix(transform, camera, transform);
    multiply_matrix(transform, screen, transform);
    VU0_LOAD_MATRIX_ROWS(transform);
    projected = Sg_PacketGetPtr();
    vu0_project_points(vertices, projected, sub->points);
    multiply_matrix(transform, normalMatrix, *entry->matrix);
    multiply_matrix(transform, lighting, transform);
    OVL_LOAD_ROWS3(9, 10, 11, transform);
    for (left = sub->faces; left > 0; left -= grp->count, grp = (Group *)tri) {
        {
            Qword *q = GS_PACKET + 2;
            q->d[0] = ((u64)grp->tex0[1] << 32) | grp->tex0[0];
            q->d[1] = GS_REG_TEX0_1;
            q = GS_PACKET + 3;
            q->d[0] = ((u64)grp->alpha[1] << 32) | grp->alpha[0];
            q->d[1] = GS_REG_ALPHA_1;
        }
        tri = (Triangle *)(grp + 1);
        sceGsSyncPath(0, 0);
        sceDmaSend(ch, GS_PACKET_DMA);
        if (grp->kind == 16) {
            for (j = 0; j < grp->count; j++, tri++) {
                ovl_triangle_normal(normal, projected[tri->vertex[0]], projected[tri->vertex[1]], projected[tri->vertex[2]]);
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
    sceGsSyncPath(0, 0);
}
