/* Shared 09128-family VU0 triangle/env-map renderer (1932 B, 10 containers). */
#include "common.h"
#include "vu0.h"
#include "vu0_overlay.h"
#include "ovl_resident.h"

typedef unsigned long u_long64;

typedef union {
    u_long128 q;
    u_long64 d[2];
} Qword;

extern Qword *g_pkt_cur;
extern float g_rot_vec[4];

extern void sceVu0RotMatrix(float *dst, float *src, float *rot);
extern u32 func_002ECF38(float z);
extern void op_packet_add_ot_model(void *pkt, s32 qwc, u32 z, s32 flag);

static inline s32 div_alpha(s32 x, s32 d)
{
    return x / d;
}

void vu0_env_tri_draw(u8 *model, void *mtx, u_long64 arg2, s32 alpha_scale_arg, s32 arg4)
{
    float rot_mtx[16] __attribute__((aligned(16)));
    float vec_one[4] __attribute__((aligned(16)));
    float vec_half[4] __attribute__((aligned(16)));
    float v_out[3][4] __attribute__((aligned(16)));
    float n_out[4] __attribute__((aligned(16)));
    u_long64 tex_mode;
    u8 *fp;
    u8 *s6;
    u8 *s3;
    Qword *s2;
    s32 rem;

    tex_mode = 5;
    if (*(u32 *)model & 4) {
        tex_mode = 0;
    }
    s3 = model + *(u32 *)(model + 4);
    fp = model + *(u32 *)(model + 8);
    s6 = model + *(u32 *)(model + 12);
    s2 = g_pkt_cur;

    sceVu0UnitMatrix(rot_mtx);
    sceVu0RotMatrix(rot_mtx, rot_mtx, g_rot_vec);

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

    rem = *(s16 *)(model + 0x10);
    while (rem > 0) {
        u8 *s0 = s3 + 0x10;
        s32 s4;
        if (*(s8 *)(s3 + 1) != 3) {
            return;
        }
        for (s4 = 0; s4 < *(s16 *)(s3 + 2); s4++) {
            Qword *t3 = s2 + 14;
            Qword *t5 = s2;
            s32 s5;

            s2++;
            s2->q = 0;
            s2->d[0] = 0xC02DC00000008001ULL;
            s2->d[1] = 0x41241241268EULL;
            s2++;
            s2->d[0] = 0x8000000044ULL;
            s2->d[1] = 0x42ULL;
            s2++;
            s5 = 0;
            s2->d[0] = tex_mode;
            s2++;
            s2->d[0] = ((u_long64)*(u32 *)(s3 + 0xC) << 32) | *(u32 *)(s3 + 0x8);
            t3->q = 0;
            s2++;

            t3->d[0] = 0xB02DC00000008001ULL;
            t3->d[1] = 0x04124124126EULL;
            t3++;
            t3->d[0] = 0x8000000048ULL;
            t3->d[1] = 0x42ULL;
            t3++;
            t3->d[0] = arg2;
            t3++;

            /* Vertex 0 */
            OVL_PROJECT_CORNER_S16(22, v_out[0], fp + *(u16 *)(s0 + 0x0C) * 6);
            OVL_PUT_STQ_S16(22, s2, s0 + 0x14);
            s2++;
            OVL_PUT_STQ_NORMAL_TO(22, n_out, t3, s6 + *(u16 *)(s0 + 0x20) * 6);
            if (n_out[2] > 0.0f) {
                s5 = 1;
            }
            t3++;
            *(u32 *)((u8 *)s2 + 0) = s0[0];
            *(u32 *)((u8 *)s2 + 4) = s0[1];
            *(u32 *)((u8 *)s2 + 8) = s0[2];
            *(s32 *)((u8 *)s2 + 12) = div_alpha(s0[3] * alpha_scale_arg, 128);
            MMI_COPY_VEC_A3(t3, s2);
            t3++;
            s2++;
            OVL_PUT_XYZF(22, s2);
            MMI_COPY_VEC_A3(t3, s2);
            t3++;
            s2++;

            /* Vertex 1 */
            OVL_PROJECT_CORNER_S16(23, v_out[1], fp + *(u16 *)(s0 + 0x0E) * 6);
            OVL_PUT_STQ_S16(23, s2, s0 + 0x18);
            s2++;
            OVL_PUT_STQ_NORMAL_TO(23, n_out, t3, s6 + *(u16 *)(s0 + 0x22) * 6);
            if (n_out[2] > 0.0f) {
                s5 = 1;
            }
            t3++;
            *(u32 *)((u8 *)s2 + 0) = s0[4];
            *(u32 *)((u8 *)s2 + 4) = s0[5];
            *(u32 *)((u8 *)s2 + 8) = s0[6];
            *(s32 *)((u8 *)s2 + 12) = div_alpha(s0[7] * alpha_scale_arg, 128);
            MMI_COPY_VEC_A3(t3, s2);
            t3++;
            s2++;
            OVL_PUT_XYZF(23, s2);
            MMI_COPY_VEC_A3(t3, s2);
            t3++;
            s2++;

            /* Vertex 2 */
            OVL_PROJECT_CORNER_S16(24, v_out[2], fp + *(u16 *)(s0 + 0x10) * 6);
            OVL_PUT_STQ_S16(24, s2, s0 + 0x1C);
            s2++;
            OVL_PUT_STQ_NORMAL_TO(24, n_out, t3, s6 + *(u16 *)(s0 + 0x24) * 6);
            if (n_out[2] > 0.0f) {
                s5 = 1;
            }
            t3++;
            *(u32 *)((u8 *)s2 + 0) = s0[8];
            *(u32 *)((u8 *)s2 + 4) = s0[9];
            *(u32 *)((u8 *)s2 + 8) = s0[10];
            *(s32 *)((u8 *)s2 + 12) = div_alpha(s0[11] * alpha_scale_arg, 128);
            MMI_COPY_VEC_A3(t3, s2);
            t3++;
            s2++;
            OVL_PUT_XYZF(24, s2);
            MMI_COPY_VEC_A3(t3, s2);
            s2++;

            {
                s32 clip;
                OVL_OFF_SCREEN_BLOCK4(clip);
                if (clip == 0) {
                    u32 z = func_002ECF38((v_out[0][2] + v_out[1][2] + v_out[2][2]) * (1.0f / 3.0f));
                    s32 qwc = 0x1A;
                    if (arg4 == 1 && s5 != 0) {
                        qwc = 0x0E;
                    }
                    if (z <= 0x02FFFFFFU) {
                        op_packet_add_ot_model(t5, qwc, z / 0x3000U, 0);
                    }
                }
            }

            s2 += 12;
            s0 += 0x28;
        }
        rem -= *(s16 *)(s3 + 2);
        s3 = s0;
    }

    g_pkt_cur = s2;
}
