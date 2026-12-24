#include "ffx/dma_channel.h"
#include "ffx/gs_regs.h"
#include "ffx/types.h"
/* Textured mesh renderer whose texture coordinates follow the view-space normals: back-face and guard-band culls
 * each triangle on VU0 and streams 20-triangle GIF packets from two alternating scratchpad banks. Unlike the
 * shared overlays/draw_animated_uv_mesh.inc.c it has no UV scroll offset, keeps the UV scale in vf12 and packs
 * XYZ2 with separate fixed-point conversions for xy and zw. */
#include "vu0.h"
#include "vu0_overlay.h"
#include "vector_ops.h"

typedef float Vec[4];
typedef Vec Matrix[4];

#include "../../textured_mesh_geometry.h"

extern void effect_copy_screen_camera_mtx(Matrix, Matrix);
extern void vu0_project_points(Vec *, Vec *, int);

#include "../../textured_mesh_matrix.h"

#include "ovl_resident.h"

/* The packets are built in two halves of the scratchpad; one is filled while the other is sent. */
#define SCRATCHPAD_BANK(bank) ((bank) == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000)
#define PACKET_TRIANGLES 20
#define TRIANGLE_QWC 10

/* One corner: the STQ by its view-space normal and, two quadwords on, the XYZ. */
#define WRITE_VERTEX(vf, k) \
    OVL_PUT_STQ_NORMAL(vf, p, normals[tri->normal[k]]); \
    p++; \
    p++; /* the prefilled colour stays */ \
    OVL_PUT_XYZ(vf, p); \
    p++

void kozuka_draw_env_mesh(struct Chr *unused, MdcHdr *mesh, Matrix model, Matrix texture, u64 tex0, int alpha)
{
    Matrix screen, camera, transform;
    Vec bias, scale;
    u32 color[4];
    Vec normal;
    MdcModelEntry *entries = mesh->entries;
    MdcModelEntry *entry;
    DmaChannel *ch;
    Qword *p;
    Qword *pkt;
    int bank = 0;
    int i, j, k, info, cnt, left, next;
    Submesh *sub;
    Group *grp;
    Triangle *tri;
    Vec *vertices, *normals, *projected;

    ch = sceDmaGetChan(2);

    /* Upload the blend and texture registers. */
    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = DMA_TAG_END(3);
    p++;
    p->ul128 = 0;
    p->ul64[0] = 0x1000000000008002ULL; /* 2 registers by address */
    p->ul64[1] = 14; /* A+D */
    p++;
    p->ul64[0] = 0x0000008000000048ULL; /* the texture added to the picture */
    p->ul64[1] = GS_REG_ALPHA_1;
    p++;
    p->ul64[0] = tex0;
    p->ul64[1] = GS_REG_TEX0_1;
    p++;
    sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(0x70000000));
    sceGsSyncPath(0, 0);
    color[0] = 128;
    color[1] = 128;
    color[2] = 128;
    color[3] = (int)(alpha << 7) / (int)color[2];

    /* Prefill both scratchpad banks with PACKET_TRIANGLES triangle packets (GIF tag and RGBAQ). */
    for (; bank < 2; bank = next) {
        next = bank + 1;
        p = SCRATCHPAD_BANK(bank & 1);
        p->ul128 = 0;
        p->ui32[0] = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
        p++;
        for (k = PACKET_TRIANGLES - 1; k >= 0; k--) {
            p->ul128 = 0;
            p->ul64[0] = 0x302DC00000008003ULL; /* blended textured triangle, 3 times the 3 registers */
            p->ul64[1] = 0x512; /* ST, RGBAQ, XYZ2 */
            copy_vec(&p[2], color);
            copy_vec(&p[5], color);
            copy_vec(&p[8], color);
            p += 10;
        }
    }

    effect_copy_screen_camera_mtx(screen, camera);
    info = 0;
    bias[0] = 1.0f;
    bias[1] = 1.0f;
    bias[2] = 1.0f;
    bias[3] = 0.0f;
    scale[0] = 0.5f;
    scale[1] = 0.5f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    cnt = 0;
    VU0_SET_I_255();
    OVL_ZERO_VF21();
    VU0_LQC2(25, 0, bias);
    VU0_LQC2(12, 0, scale);
    VU0_SET_GUARD_BAND(20);
    OVL_LOAD_ROWS4(5, 6, 7, 8, texture);

    pkt = (Qword *)0x70000000;
    p = pkt;
    p++;
    for (i = 0, entry = entries; i < mesh->count; entry++, i++) {
        sub = meshPart(entry);
        grp = meshGroups(sub);
        vertices = meshVertices(sub);
        normals = meshNormals(sub);
        multiply_matrix(transform, model, entry->mat);
        multiply_matrix(transform, camera, transform);
        multiply_matrix(transform, screen, transform);
        VU0_LOAD_MATRIX_ROWS(transform);
        projected = Sg_PacketGetPtr();
        vu0_project_points(vertices, projected, sub->points);
        for (left = sub->faces; left > 0; left -= grp->count, grp = (Group *)tri) {
            tri = (Triangle *)(grp + 1);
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
                        p = SCRATCHPAD_BANK(info);
                        pkt = p;
                        p->ul128 = 0;
                        p->ui32[0] = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
                        p++;
                    }
                }
            }
            if (cnt != 0) {
                pkt->ul128 = 0;
                pkt->ui32[0] = DMA_TAG_END(cnt * TRIANGLE_QWC);
                cnt = 0;
                sceGsSyncPath(0, 0);
                sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(pkt));
                info ^= 1;
                p = SCRATCHPAD_BANK(info);
                pkt = p;
                p->ul128 = 0;
                p->ui32[0] = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
                p++;
            }
        }
    }
    sceGsSyncPath(0, 0);
}
