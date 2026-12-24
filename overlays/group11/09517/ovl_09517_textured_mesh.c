#include "ffx/dma_channel.h"
#include "ffx/gs_regs.h"
#include "ffx/types.h"
/* Dual-texture textured mesh renderer: like the 9392 normal-mapped renderer, but every visible triangle is
 * emitted twice in one GIF packet, once per texture, with its STQ taken from a different texture matrix
 * (vf5..vf8 and vf9..vf12) and offset (vf17 / vf15). Triangles are back-face and guard-band culled on VU0 and
 * streamed in 20-triangle packets from two alternating scratchpad banks. */
#include "vu0.h"
#include "vu0_overlay.h"
#include "../../dual_texture_mesh.h"

typedef float Vec[4];
typedef Vec Matrix[4];

#include "../../textured_mesh_geometry.h"

extern void effect_copy_screen_camera_mtx(Matrix, Matrix);
extern void vu0_project_points_pipelined(Vec *, Vec *, int);

#include "../../textured_mesh_matrix.h"

#include "ovl_resident.h"

/* The packets are built in two halves of the scratchpad; one is filled while the other is sent. */
#define SCRATCHPAD_BANK(bank) ((bank) == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000)
#define PACKET_TRIANGLES 20
#define TRIANGLE_QWC 23

/* One corner of both passes (the second is 11 quadwords later): the STQs and, two quadwords on, the XYZF. */
#define WRITE_VERTEX(vf, k) \
    OVL_PUT_STQ_SCROLL_POSITION_2(vf, p, normals[tri->normal[k]], vertices[tri->vertex[k]]); \
    p++; \
    p++; \
    OVL_PUT_XYZF_RAISED_2(vf, p); \
    p++

/* One corner is three quadwords: STQ, colour (written by the prefill) and XYZF. */
#define SKIP_VERTEX() \
    p++; \
    p++; \
    p++

static inline void copy_qword(void *dst, const void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

static inline void face_normal(float *normal, float *a, float *b, float *c)
{
    OVL_FACE_NORMAL(normal, a, b, c);
}

void mesh_draw_dual_scrolling_uv(void *unused, MdcHdr *mesh, Matrix model, Matrix texture, Matrix texture2,
                   u64 tex0, u64 tex1, const MeshColor *color0, const MeshColor *color1,
                   float u0, float v0, float u1, float v1)
{
    MdcModelEntry *entry;
    int i;
    Matrix screen, camera, transform;
    Vec bias, scale, positionScale;
    Vec normal;
    DmaChannel *ch;
    Qword *p;
    Qword *pkt;
    int bank = 0;
    int j, k, info, cnt, left, next;
    Submesh *sub;
    Group *grp;
    Triangle *tri;
    Vec *vertices, *normals, *projected;
    Vec *cam;
    MdcModelEntry *entries = mesh->entries;

    ch = sceDmaGetChan(2);
    cam = camera;

    /* Prefill both scratchpad banks with PACKET_TRIANGLES two-pass triangle packets. */
    for (; bank < 2; bank = next) {
        next = bank + 1;
        p = SCRATCHPAD_BANK(bank & 1);
        p->ul128 = 0;
        p->ui32[0] = DMA_TAG_END(PACKET_TRIANGLES * TRIANGLE_QWC);
        p++;
        for (k = PACKET_TRIANGLES - 1; k >= 0; k--) {
            p->ul128 = 0;
            p->ul64[0] = 0xB02DC00000008002ULL; /* blended textured triangle, 2 times the 11 registers */
            p->ul64[1] = 0x04124124126EULL; /* A+D, TEX0_1, then ST, RGBAQ, XYZF2 for each corner */
            p++;
            p->ul64[0] = 0x0000008000000042ULL; /* the texture taken off the picture */
            p->ul64[1] = GS_REG_ALPHA_1;
            p++;
            p->ul64[0] = tex0;
            p->ul64[1] = GS_REG_TEX0_1;
            p++;
            copy_qword(&p[1], color0);
            copy_qword(&p[4], color0);
            copy_qword(&p[7], color0);
            p += 9;
            p->ul64[0] = 0x0000008000000048ULL; /* the texture added to the picture */
            p->ul64[1] = GS_REG_ALPHA_1;
            p++;
            p->ul64[0] = tex1;
            p->ul64[1] = GS_REG_TEX0_1;
            p++;
            copy_qword(&p[1], color1);
            copy_qword(&p[4], color1);
            copy_qword(&p[7], color1);
            p += 9;
        }
    }

    effect_copy_screen_camera_mtx(screen, cam);
    info = 0;
    bias[0] = 1.0f;
    bias[1] = 1.0f;
    bias[2] = 1.0f;
    bias[3] = 0.0f;
    scale[0] = 0.5f;
    scale[1] = 0.5f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    positionScale[0] = 0.0003f;
    positionScale[1] = 0.0003f;
    positionScale[2] = 0.0f;
    positionScale[3] = 0.0f;
    cnt = 0;
    VU0_SET_I_255();
    OVL_ZERO_VF21();
    VU0_LQC2(25, 0, bias);
    VU0_LQC2(19, 0, scale);
    VU0_LQC2(16, 0, positionScale);
    VU0_SET_GUARD_BAND(20);
    OVL_LOAD_ROWS4(5, 6, 7, 8, texture);
    OVL_LOAD_ROWS4(9, 10, 11, 12, texture2);
    bias[0] = u0;
    bias[1] = v0;
    scale[0] = u1;
    scale[1] = v1;
    bias[2] = 100.0f;
    scale[2] = 100.0f;
    bias[3] = 0.0f;
    scale[3] = 0.0f;
    VU0_LQC2(17, 0, bias);
    VU0_LQC2(15, 0, scale);

    pkt = (Qword *)0x70000000;
    p = (Qword *)0x70000010;
    for (i = 0, entry = entries; i < mesh->count; entry++, i++) {
        sub = meshPart(entry);
        grp = meshGroups(sub);
        vertices = meshVertices(sub);
        normals = meshNormals(sub);
        multiply_matrix(transform, model, entry->mat);
        multiply_matrix(transform, cam, transform);
        multiply_matrix(transform, screen, transform);
        VU0_LOAD_MATRIX_ROWS(transform);
        projected = Sg_PacketGetPtr();
        vu0_project_points_pipelined(vertices, projected, sub->points);
        for (left = sub->faces; left > 0; left -= grp->count, grp = (Group *)tri) {
            tri = (Triangle *)(grp + 1);
            if (grp->kind == 16) {
                for (j = 0; j < grp->count; j++, tri++) {
                    face_normal(normal, projected[tri->vertex[0]], projected[tri->vertex[1]], projected[tri->vertex[2]]);
                    if (normal[2] > 0.0f) {
                        continue;
                    }
                    {
                        u32 clipped;

                        OVL_OFF_SCREEN_SPLIT(clipped);
                        if (clipped != 0) {
                            continue;
                        }
                    }
                    p += 3; /* the tags of the first pass */
                    WRITE_VERTEX(22, 0);
                    WRITE_VERTEX(23, 1);
                    WRITE_VERTEX(24, 2);
                    /* DEBT(ORDER): p += 11 in steps, the second pass is written already. The number of statements decides two
                     * registers (gcse). */
                    p += 2;
                    SKIP_VERTEX();
                    SKIP_VERTEX();
                    SKIP_VERTEX();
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
