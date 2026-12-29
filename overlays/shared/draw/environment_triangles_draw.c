/* Shared 09128-family VU0 triangle/env-map renderer (1932 B, 10 containers). */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/types.h"
#include "ffx/gs_prim.h"
#include "ffx/gs_values.h"
#include "vu0.h"
#include "vu0_overlay.h"
#include "shared/battle/resident_api.h"

typedef unsigned long u_long64;

#define ENV_TRI_PRIM SCE_GS_SET_PRIM(GS_PRIM_TRIANGLE, 1, 1, 0, 1, 0, 0, 0, 0)
#define ENV_TRI_REGS GIF_REGS_TRIANGLE(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZF2)

typedef struct EnvTriModel {
    u32 flags;          /* 0x00 */
    u32 groupOff;       /* 0x04 */
    u32 vertOff;        /* 0x08 */
    u32 normOff;        /* 0x0C */
    s16 faceCount;      /* 0x10 */
} EnvTriModel;

typedef struct EnvTriFace {
    u8 color[3][4];     /* 0x00 */
    u16 vertIdx[3];     /* 0x0C */
    u16 pad12;          /* 0x12 */
    s16 uv[3][2];       /* 0x14 */
    u16 normIdx[3];     /* 0x20 */
    u16 pad26;          /* 0x26 */
} EnvTriFace;

typedef struct EnvTriGroup {
    u8 unk00;           /* 0x00 */
    s8 kind;            /* 0x01 */
    s16 count;          /* 0x02 */
    u32 unk04;          /* 0x04 */
    u32 texLo;          /* 0x08 */
    u32 texHi;          /* 0x0C */
    EnvTriFace faces[1]; /* 0x10 */
} EnvTriGroup;

typedef s16 EnvTriVec3s[3];

extern Qword *g_env_tri_packet_ptr;
extern Vec4 g_rot_vec;

extern u32 fptoui(float z);
extern void op_packet_add_ot_model(void *pkt, s32 qwc, s32 z, s32 flag);

static inline s32 div_alpha(s32 x, s32 d)
{
    return x / d;
}

void vu0_env_tri_draw(EnvTriModel *model, void *mtx, u_long64 envTexture, s32 alpha, s32 cullEnv)
{
    float rot_mtx[16] __attribute__((aligned(16)));
    float vec_one[4] __attribute__((aligned(16)));
    float vec_half[4] __attribute__((aligned(16)));
    float v_out[3][4] __attribute__((aligned(16)));
    float n_out[4] __attribute__((aligned(16)));
    u_long64 clamp;
    EnvTriVec3s *verts;
    EnvTriVec3s *norms;
    EnvTriGroup *group;
    Qword *pkt;
    s32 remaining;

    clamp = 5;
    if (model->flags & 4) {
        clamp = 0;
    }
    group = (EnvTriGroup *)((u8 *)model + model->groupOff);
    verts = (EnvTriVec3s *)((u8 *)model + model->vertOff);
    norms = (EnvTriVec3s *)((u8 *)model + model->normOff);
    pkt = g_env_tri_packet_ptr;

    sceVu0UnitMatrix(rot_mtx);
    sceVu0RotMatrix(rot_mtx, rot_mtx, &g_rot_vec.x);

    vec_one[0] = 1.0f;
    vec_one[1] = 1.0f;
    vec_one[2] = 1.0f;
    vec_one[3] = 0.0f;
    vec_half[0] = 0.5f;
    vec_half[1] = 0.5f;
    vec_half[2] = 0.0f;
    vec_half[3] = 0.0f;

    VU0_SET_I_255();
    OVL_ZERO_VF21_LOAD_2(25, vec_one, 19, vec_half);
    VU0_SET_GUARD_BAND(20);
    OVL_LOAD_ROWS4(5, 6, 7, 8, rot_mtx);
    VU0_LOAD_MATRIX_ROWS(mtx);

    remaining = model->faceCount;
    while (remaining > 0) {
        EnvTriFace *face = group->faces;
        s32 i;
        if (group->kind != 3) {
            return;
        }
        for (i = 0; i < group->count; i++) {
            Qword *env_pkt = pkt + 14;
            Qword *ot_pkt = pkt;
            s32 front_facing;

            pkt++;
            pkt->ul128 = 0;
            pkt->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, ENV_TRI_PRIM, 0, 12);
            pkt->ul64[1] = GIF_REGS3(GIF_REG_AD, GIF_REG_CLAMP_1, GIF_REG_TEX0_1) | (ENV_TRI_REGS << 12);
            pkt++;
            pkt->ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 128);
            pkt->ul64[1] = GS_REG_ALPHA_1;
            pkt++;
            front_facing = 0;
            pkt->ul64[0] = clamp;
            pkt++;
            pkt->ul64[0] = ((u_long64)group->texHi << 32) | group->texLo;
            env_pkt->ul128 = 0;
            pkt++;

            env_pkt->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, ENV_TRI_PRIM, 0, 11);
            env_pkt->ul64[1] = GIF_REGS2(GIF_REG_AD, GIF_REG_TEX0_1) | (ENV_TRI_REGS << 8);
            env_pkt++;
            env_pkt->ul64[0] = SCE_GS_SET_ALPHA(0, 2, 0, 1, 128);
            env_pkt->ul64[1] = GS_REG_ALPHA_1;
            env_pkt++;
            env_pkt->ul64[0] = envTexture;
            env_pkt++;

            /* Vertex 0 */
            OVL_PROJECT_CORNER_S16(22, v_out[0], verts[face->vertIdx[0]]);
            OVL_PUT_STQ_S16(22, pkt, face->uv[0]);
            pkt++;
            OVL_PUT_STQ_NORMAL_TO(22, n_out, env_pkt, norms[face->normIdx[0]]);
            if (n_out[2] > 0.0f) {
                front_facing = 1;
            }
            env_pkt++;
            pkt->ui32[0] = face->color[0][0];
            pkt->ui32[1] = face->color[0][1];
            pkt->ui32[2] = face->color[0][2];
            pkt->ui32[3] = div_alpha(face->color[0][3] * alpha, 128);
            MMI_COPY_VEC_A3(env_pkt, pkt);
            env_pkt++;
            pkt++;
            OVL_PUT_XYZF(22, pkt);
            MMI_COPY_VEC_A3(env_pkt, pkt);
            env_pkt++;
            pkt++;

            /* Vertex 1 */
            OVL_PROJECT_CORNER_S16(23, v_out[1], verts[face->vertIdx[1]]);
            OVL_PUT_STQ_S16(23, pkt, face->uv[1]);
            pkt++;
            OVL_PUT_STQ_NORMAL_TO(23, n_out, env_pkt, norms[face->normIdx[1]]);
            if (n_out[2] > 0.0f) {
                front_facing = 1;
            }
            env_pkt++;
            pkt->ui32[0] = face->color[1][0];
            pkt->ui32[1] = face->color[1][1];
            pkt->ui32[2] = face->color[1][2];
            pkt->ui32[3] = div_alpha(face->color[1][3] * alpha, 128);
            MMI_COPY_VEC_A3(env_pkt, pkt);
            env_pkt++;
            pkt++;
            OVL_PUT_XYZF(23, pkt);
            MMI_COPY_VEC_A3(env_pkt, pkt);
            env_pkt++;
            pkt++;

            /* Vertex 2 */
            OVL_PROJECT_CORNER_S16(24, v_out[2], verts[face->vertIdx[2]]);
            OVL_PUT_STQ_S16(24, pkt, face->uv[2]);
            pkt++;
            OVL_PUT_STQ_NORMAL_TO(24, n_out, env_pkt, norms[face->normIdx[2]]);
            if (n_out[2] > 0.0f) {
                front_facing = 1;
            }
            env_pkt++;
            pkt->ui32[0] = face->color[2][0];
            pkt->ui32[1] = face->color[2][1];
            pkt->ui32[2] = face->color[2][2];
            pkt->ui32[3] = div_alpha(face->color[2][3] * alpha, 128);
            MMI_COPY_VEC_A3(env_pkt, pkt);
            env_pkt++;
            pkt++;
            OVL_PUT_XYZF(24, pkt);
            MMI_COPY_VEC_A3(env_pkt, pkt);
            pkt++;

            {
                s32 clip;
                OVL_OFF_SCREEN_BLOCK4(clip);
                if (clip == 0) {
                    u32 z = fptoui((v_out[0][2] + v_out[1][2] + v_out[2][2]) * (1.0f / 3.0f));
                    s32 qwc = 0x1A; /* both passes */
                    if (cullEnv == 1 && front_facing != 0) {
                        qwc = 0x0E; /* without the environment pass */
                    }
                    if (z <= 0x02FFFFFFU) {
                        op_packet_add_ot_model(ot_pkt, qwc, z / 0x3000U, 0);
                    }
                }
            }

            pkt += 12;
            face++;
        }
        remaining -= group->count;
        group = (EnvTriGroup *)face;
    }

    g_env_tri_packet_ptr = pkt;
}
