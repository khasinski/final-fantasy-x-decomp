/* Shared 09128-family VU0 triangle/env-map renderer (1932 B, 10 containers). */
#include "common.h"
#include "vu0.h"
#include "ovl_resident.h"

typedef unsigned long u_long64;

typedef union {
    u_long128 q;
    u_long64 d[2];
} Qword;

extern u32 g_pkt_cur;
extern float g_rot_vec[4];

extern void sceVu0RotMatrix(float *dst, float *src, float *rot);
extern u32 func_002ECF38(float z);
extern void op_packet_add_ot_model(void *pkt, s32 qwc, u32 z, s32 flag);

static inline s32 div_alpha(s32 x, s32 d)
{
    return x / d;
}

#define LOAD_VTX_POS(ptr, vf_out, dst_out) \
    __asm__ volatile( \
        "addiu    $10, $0, 1\n" \
        "lh       $7, 0(%1)\n" \
        "lh       $8, 2(%1)\n" \
        "lh       $9, 4(%1)\n" \
        "pextlw   $7, $9, $7\n" \
        "pextlw   $9, $10, $8\n" \
        "pextlw   $7, $9, $7\n" \
        "qmtc2.ni $7, $vf31\n" \
        "vitof0.xyzw $vf31, $vf31\n" \
        "vmulax.xyzw ACC, $vf1, $vf31x\n" \
        "vmadday.xyzw ACC, $vf2, $vf31y\n" \
        "vmaddaz.xyzw ACC, $vf3, $vf31z\n" \
        "vmaddw.xyzw $vf30, $vf4, $vf31w\n" \
        "vdiv     Q, $vf0w, $vf30w\n" \
        "vwaitq\n" \
        "vmulq.xyz $vf" #vf_out ", $vf30, Q\n" \
        "vmulq.w  $vf" #vf_out ", $vf0, Q\n" \
        "sqc2     $vf" #vf_out ", 0x0(%0)" \
        : \
        : "r"(dst_out), "r"(ptr) \
        : "$7", "$8", "$9", "$10", "memory")

#define LOAD_VTX_UV(ptr, vf_w, dst_pkt) \
    __asm__ volatile( \
        "addiu    $9, $0, 0x1000\n" \
        "lh       $7, 0(%1)\n" \
        "lh       $8, 2(%1)\n" \
        "pextlw   $7, $9, $7\n" \
        "pextlw   $9, $0, $8\n" \
        "pextlw   $7, $9, $7\n" \
        "qmtc2.ni $7, $vf31\n" \
        "vitof12.xyzw $vf31, $vf31\n" \
        "vmulw.xyz $vf31, $vf31, $vf" #vf_w "w\n" \
        "sqc2     $vf31, 0x0(%0)" \
        : \
        : "r"(dst_pkt), "r"(ptr) \
        : "$7", "$8", "$9", "memory")

#define LOAD_VTX_NORM(ptr, vf_w, n_dst, t3_pkt) \
    __asm__ volatile( \
        "addiu    $10, $0, 0x1000\n" \
        "lh       $7, 0(%2)\n" \
        "lh       $8, 2(%2)\n" \
        "lh       $9, 4(%2)\n" \
        "pextlw   $7, $9, $7\n" \
        "pextlw   $9, $10, $8\n" \
        "pextlw   $7, $9, $7\n" \
        "qmtc2.ni $7, $vf18\n" \
        "vitof12.xyzw $vf18, $vf18\n" \
        "vmulax.xyzw ACC, $vf5, $vf18x\n" \
        "vmadday.xyzw ACC, $vf6, $vf18y\n" \
        "vmaddaz.xyzw ACC, $vf7, $vf18z\n" \
        "vmaddw.xyzw $vf31, $vf8, $vf18w\n" \
        "sqc2     $vf31, 0x0(%0)\n" \
        "vadd.xy  $vf31, $vf31, $vf25\n" \
        "vmul.xy  $vf31, $vf31, $vf19\n" \
        "vadd.z   $vf31, $vf0, $vf25\n" \
        "vmulw.xyz $vf31, $vf31, $vf" #vf_w "w\n" \
        "sqc2     $vf31, 0x0(%1)" \
        : \
        : "r"(n_dst), "r"(t3_pkt), "r"(ptr) \
        : "$7", "$8", "$9", "$10", "memory")

void ovl_09128_45b8(u8 *model, void *mtx, u_long64 arg2, s32 alpha_scale_arg, s32 arg4)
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
    s2 = (Qword *)g_pkt_cur;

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

    __asm__ volatile("lui      $7, 0x437F\n"
                     "ctc2.ni  $7, $vi21"
                     :
                     :
                     : "$7");
    __asm__ volatile("vsub.xyzw $vf21, $vf0, $vf0\n"
                     "lqc2     $vf25, 0x0(%0)\n"
                     "lqc2     $vf19, 0x0(%1)"
                     :
                     : "r"(vec_one), "r"(vec_half)
                     : "memory");
    __asm__ volatile("lui      $7, 0x4580\n"
                     "dsll     $7, $7, 16\n"
                     "ori      $7, $7, 0x4580\n"
                     "dsll     $7, $7, 16\n"
                     "qmtc2.ni $7, $vf20"
                     :
                     :
                     : "$7");
    __asm__ volatile("lqc2     $vf5, 0x00(%0)\n"
                     "lqc2     $vf6, 0x10(%0)\n"
                     "lqc2     $vf7, 0x20(%0)\n"
                     "lqc2     $vf8, 0x30(%0)"
                     :
                     : "r"(rot_mtx)
                     : "memory");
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
            LOAD_VTX_POS(fp + *(u16 *)(s0 + 0x0C) * 6, 22, v_out[0]);
            LOAD_VTX_UV(s0 + 0x14, 22, s2);
            s2++;
            LOAD_VTX_NORM(s6 + *(u16 *)(s0 + 0x20) * 6, 22, n_out, t3);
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
            __asm__ volatile("vftoi4.xyzw $vf31, $vf22\n"
                             "sqc2     $vf31, 0x0(%0)"
                             :
                             : "r"(s2)
                             : "memory");
            MMI_COPY_VEC_A3(t3, s2);
            t3++;
            s2++;

            /* Vertex 1 */
            LOAD_VTX_POS(fp + *(u16 *)(s0 + 0x0E) * 6, 23, v_out[1]);
            LOAD_VTX_UV(s0 + 0x18, 23, s2);
            s2++;
            LOAD_VTX_NORM(s6 + *(u16 *)(s0 + 0x22) * 6, 23, n_out, t3);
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
            __asm__ volatile("vftoi4.xyzw $vf31, $vf23\n"
                             "sqc2     $vf31, 0x0(%0)"
                             :
                             : "r"(s2)
                             : "memory");
            MMI_COPY_VEC_A3(t3, s2);
            t3++;
            s2++;

            /* Vertex 2 */
            LOAD_VTX_POS(fp + *(u16 *)(s0 + 0x10) * 6, 24, v_out[2]);
            LOAD_VTX_UV(s0 + 0x1C, 24, s2);
            s2++;
            LOAD_VTX_NORM(s6 + *(u16 *)(s0 + 0x24) * 6, 24, n_out, t3);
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
            __asm__ volatile("vftoi4.xyzw $vf31, $vf24\n"
                             "sqc2     $vf31, 0x0(%0)"
                             :
                             : "r"(s2)
                             : "memory");
            MMI_COPY_VEC_A3(t3, s2);
            s2++;

            {
                s32 clip;
                __asm__ volatile("vnop\n"
                                 "ctc2.ni  $0, $vi16");
                __asm__ volatile("vsub.xyw $vf30, $vf22, $vf21\n"
                                 "vsub.xy  $vf30, $vf20, $vf22");
                __asm__ volatile("vsub.xyw $vf30, $vf23, $vf21\n"
                                 "vsub.xy  $vf30, $vf20, $vf23");
                __asm__ volatile("vsub.xyw $vf30, $vf24, $vf21\n"
                                 "vsub.xy  $vf30, $vf20, $vf24\n"
                                 "vnop\n"
                                 "vnop\n"
                                 "vnop\n"
                                 "vnop\n"
                                 "vnop\n"
                                 "cfc2.ni  $7, $vi16\n"
                                 "andi     %0, $7, 0xC0"
                                 : "=r"(clip)
                                 :
                                 : "$7");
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

    g_pkt_cur = (u32)s2;
}
