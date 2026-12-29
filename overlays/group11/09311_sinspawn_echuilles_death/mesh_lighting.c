#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/types.h"
#include "shared/draw/packet/resident_packet.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"

extern u64 g_GsEnvInitPacket[];

extern void vu0_project_points_both(float *, float *, int, float *, float *);
extern double fabs(double);

static inline void copy_qword(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

#define CORNER(k, vf)                                                                              \
    {                                                                                              \
        float x;                                                                                   \
        float y;                                                                                   \
        float u;                                                                                   \
        float v;                                                                                   \
                                                                                                   \
        p += 3;                                                                                    \
        nv = norm_buf[tri->n[k]];                                                                  \
        pv = view_buf[tri->face.v[k]];                                                             \
        x = pv[0];                                                                                 \
        y = pv[1];                                                                                 \
        x = x * bezier_eval_quad(0.5f, 1.0f, 1.0f, nv[0]) - min_x;                                    \
        y = y * bezier_eval_quad(0.5f, 1.0f, 1.0f, nv[1]) - min_y;                                    \
        u = x / width;                                                                             \
        v = y / height;                                                                            \
        st[0] = s_min * (1.0f - u) + s_max * u;                                                    \
        st[1] = t_min * (1.0f - v) + t_max * v;                                                    \
        OVL_PUT_STQ(vf, p, st); \
        OVL_PUT_XYZ(vf, p + 2);                                                             \
    }

/* Copy the framebuffer to VRAM and draw a refractive/lit OMD mesh using screen-space UV projection. */
void mesh_draw_lit_dual_mode(OmdH *mesh, float *view, float *light, u32 fix, int mode)
{
    float screenMatrix[16];
    float cameraMatrix[16];
    float modelScreen[16];
    float modelCamera[16];
    float st[4];
    float normal[4];
    u32 color[4];
    float face[4];
    float *nv;
    float *pv;
    s32 info;
    DmaChannel *ch;
    s16 *normals;
    float (*proj_buf)[4];
    float (*view_buf)[4];
    float (*norm_buf)[4];
    OmdPrimH *group;
    int triangles;
    Qword *p;
    Qword *pkt;
    u64 alpha;
    int j;
    int i;
    OmdG3L *tri;
    s16 *src;
    float (*vert_buf)[4];
    float (*uv_buf)[4];
    float min_x, max_x, min_y, max_y;
    float s_min, s_max, t_min, t_max;
    float width, height;
    int remaining;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    PACKET_DMA_TAG(p, 19);

    Sg_GetDBuffDC(&info);
    {
        s32 field = info;

        PACKET_COPY_SCREEN(p, field, g_GsEnvInitPacket);
    }

    PACKET_GIF_TAG(p, SCE_GIF_SET_TAG(6, 1, 0, 0, 0, 1), GIF_REG_AD);
    PACKET_ADD(p, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2), GS_REG_TEST_1);
    PACKET_ADD(p, SCE_GS_SET_TEX1(1, 0, 1, 0, 0, 0, 0), GS_REG_TEX1_1);
    PACKET_ADD(p, SCE_GS_SET_ZBUF(0x108, SCE_GS_PSMZ24, 0), GS_REG_ZBUF_1);
    PACKET_ADD(p, SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 415), GS_REG_CLAMP_1);
    PACKET_ADD(p, SCE_GS_SET_TEXA(0x80, 1, 0x80), GS_REG_TEXA);
    p->ul64[0] = 1;
    p->ul64[1] = 0x45; /* DTHE */
    PACKET_SEND(ch);

    alpha = (u64)fix << 32;
    color[0] = 0x80;
    color[1] = 0x80;
    color[2] = 0x80;
    color[3] = 0x80;
    for (i = 0; i < 2; i++) {
        p = SCRATCHPAD_BANK_AT(i & 1, 16);
        PACKET_DMA_TAG(p, 12);
        /* One packet bank per pass; retail counts the bank loop down to -1. */
        for (j = 0; j >= 0; j--) {
            u64 giftag = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE | GS_PRIM_GOURAUD | GS_PRIM_TEXTURED | GS_PRIM_BLEND, 0, 11);
            u64 regs = 0x05125125126EULL;
            u64 alphareg = GS_REG_ALPHA_1;
            u64 tex0 = SCE_GS_SET_TEX0(0x1A00, 8, SCE_GS_PSMCT16S, 9, 9, 1, 0, 0, 0, 0, 0, 0);

            PACKET_GIF_TAG(p, giftag, regs);
            PACKET_ADD(p, alpha | 0x64, alphareg);
            p->ul64[0] = tex0;
            p++;
            copy_qword(&p[1], color);
            copy_qword(&p[4], color);
            copy_qword(&p[7], color);
            p += 9;
        }
    }

    ch = sceDmaGetChan(2);
    triangles = 0;
    effect_copy_screen_camera_mtx(screenMatrix, cameraMatrix);
    info = 0;
    st[2] = 1.0f;
    st[3] = 0.0f;
    normal[3] = 1.0f;
    VU0_SET_I_255();
    OVL_ZERO_VF21();
    VU0_SET_GUARD_BAND(20);
    VU0_LQC2(5, 0, light);
    VU0_LQC2(6, 16, light);
    VU0_LQC2(7, 32, light);
    VU0_LQC2(8, 48, light);
    group = (OmdPrimH *)((u8 *)mesh + mesh->pa);
    src = (s16 *)((u8 *)mesh + mesh->va);
    {
        normals = (s16 *)((u8 *)mesh + mesh->na);

        pkt = (Qword *)0x70000100;
        p = (Qword *)0x70000110;
        OVL_MUL_MATRIX_VF31(modelCamera, cameraMatrix, view);
        OVL_MUL_MATRIX_VF31(modelScreen, screenMatrix, modelCamera);
        VU0_LOAD_MATRIX_ROWS(modelScreen);
        modelCamera[12] = 0.0f;
        modelCamera[13] = 0.0f;
        modelCamera[14] = 0.0f;
        proj_buf = (void *)Sg_PacketGetPtr();
        view_buf = (float (*)[4])((u8 *)Sg_PacketGetPtr() + 0x10000);
        vert_buf = (float (*)[4])((u8 *)Sg_PacketGetPtr() + 0x20000);
        uv_buf = (float (*)[4])((u8 *)Sg_PacketGetPtr() + 0x30000);
        norm_buf = (float (*)[4])((u8 *)Sg_PacketGetPtr() + 0x40000);
        if (mode == 1) {
            pv = vert_buf[0];
            for (i = 0; i < mesh->vc; i++) {
                pv[0] = src[i * 3 + 0];
                pv[1] = src[i * 3 + 1];
                pv[2] = src[i * 3 + 2];
                pv[3] = 1.0f;
                pv += 4;
            }
            vu0_project_points_both(vert_buf[0], proj_buf[0], mesh->vc, view_buf[0], modelCamera);
            normal[3] = 1.0f;
            nv = norm_buf[0];
            for (i = 0; i < mesh->nc; i++) {
                s16 *row = &normals[i * 3];

                normal[0] = row[0] * (1.0f / 4096.0f);
                normal[1] = row[1] * (1.0f / 4096.0f);
                normal[2] = row[2] * (1.0f / 4096.0f);
                OVL_XFORM_VF18(nv, normal);
                nv[0] = fabs(nv[0]);
                nv[1] = fabs(nv[1]);
                nv += 4;
            }
        }
    }

    min_x = 100000.0f;
    max_x = -100000.0f;
    min_y = 100000.0f;
    max_y = -100000.0f;
    {
    pv = view_buf[0];
    for (i = 0; i < mesh->vc; i++) {
        float vx = pv[0];
        float vy = pv[1];

        if (vx < min_x) {
            min_x = vx;
        }
        if (max_x < vx) {
            max_x = vx;
        }
        if (vy < min_y) {
            min_y = vy;
        }
        if (max_y < vy) {
            max_y = vy;
        }
        pv += 4;
    }
    }
    width = max_x - min_x;
    height = max_y - min_y;
    {
        float *in = proj_buf[0];
        float *out = uv_buf[0];

        s_min = t_min = 1.0f;
        s_max = t_max = -1.0f;
        for (i = 0; i < mesh->vc; i++) {
            float ux = (in[0] - 1792.0f) * (1.0f / 512.0f);
            float uy = (in[1] - 1840.0f) * (1.0f / 512.0f);

            out[0] = ux;
            out[1] = uy;
            if (ux < s_min) {
                s_min = ux;
            }
            if (s_max < ux) {
                s_max = ux;
            }
            if (uy < t_min) {
                t_min = uy;
            }
            if (t_max < uy) {
                t_max = uy;
            }
            in += 4;
            out += 4;
        }
    }

    for (remaining = mesh->pc; remaining > 0; remaining -= group->pc, group = (OmdPrimH *)tri) {
        tri = (OmdG3L *)(group + 1);
        if (group->ptype == 1) {
            for (i = 0; i < group->pc; i++, tri++) {
                ovl_triangle_normal(face, proj_buf[tri->face.v[0]], proj_buf[tri->face.v[1]], proj_buf[tri->face.v[2]]);
                if (face[2] < 0.0f) {
                    continue;
                }
                {
                    u32 clipped;

                    OVL_OFF_SCREEN_BLOCK(clipped);
                    if (clipped != 0) {
                        continue;
                    }
                }
                CORNER(0, 22);
                CORNER(1, 23);
                CORNER(2, 24);
                p += 3;
                if (++triangles >= 1) {
                    sceGsSyncPath(0, 0);
                    sceDmaSend(ch, (void *)((uptr)pkt | 0x80000000U));
                    triangles = 0;
                    info = (info + 1) & 1;
                    p = info == 0 ? (Qword *)0x70000100 : (Qword *)0x70002100;
                    pkt = p;
                    PACKET_DMA_TAG(p, 12);
                }
            }
        }
        if (triangles != 0) {
            pkt->ul128 = 0;
            pkt->ui32[0] = (triangles * 12) | 0x70000000;
            triangles = 0;
            sceGsSyncPath(0, 0);
            sceDmaSend(ch, (void *)((uptr)pkt | 0x80000000U));
            info = (info + 1) & 1;
            p = info == 0 ? (Qword *)0x70000100 : (Qword *)0x70002100;
            pkt = p;
            PACKET_DMA_TAG(p, 12);
        }
    }

    sceGsSyncPath(0, 0);
    p = (Qword *)0x70000000;
    PACKET_DMA_TAG(p, 2);
    PACKET_GIF_TAG(p, SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1), GIF_REG_AD);
    p->ul64[0] = 0;
    p->ul64[1] = 0x45; /* DTHE */
    PACKET_SEND(ch);
}
