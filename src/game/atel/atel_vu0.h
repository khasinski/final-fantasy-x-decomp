#ifndef FFX_ATEL_VU0_H
#define FFX_ATEL_VU0_H

/* VU0 helpers of the 3D sound position code (Snd3dFootRequest). The registers carry the values between them:
 *   $vf16-$vf19   the camera matrix, which stays loaded from one sound to the next (g_AtelSndVu0MatrixKind)
 *   $vf24, $vf25  start and end of the sound source in camera space
 *   $vf26, Q      the distance */
#include "vu0.h"

static inline void atel_snd_load_camera(const void *m)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf16, 0(%0)\n\tlqc2 $vf17, 0x10(%0)\n\tlqc2 $vf18, 0x20(%0)\n\tlqc2 $vf19, 0x30(%0)"
                     : : "r"(m) : "memory");
#else
    vu0m_load4(&vu0_regs.vf[16], m);
#endif
}

/* start = camera * v */
static inline void atel_snd_transform_start(const void *v)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf24, 0(%0)\n\tvmulax.xyzw ACC, $vf16, $vf24x\n\tvmadday.xyzw ACC, $vf17, $vf24y\n\t"
                     "vmaddaz.xyzw ACC, $vf18, $vf24z\n\tvmaddw.xyzw $vf24, $vf19, $vf24w" : : "r"(v) : "memory");
#else
    vu0m_apply(&vu0_regs.vf[24], &vu0_regs.vf[16], v);
#endif
}

/* *b = end = camera * *b, *a = start */
static inline void atel_snd_transform_end(void *a, void *b)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf25, 0(%0)\n\tvmulax.xyzw ACC, $vf16, $vf25x\n\tvmadday.xyzw ACC, $vf17, $vf25y\n\t"
                     "vmaddaz.xyzw ACC, $vf18, $vf25z\n\tvmaddw.xyzw $vf25, $vf19, $vf25w\n\t"
                     "sqc2 $vf24, 0(%1)\n\tsqc2 $vf25, 0(%0)" : : "r"(b), "r"(a) : "memory");
#else
    vu0m_apply(&vu0_regs.vf[25], &vu0_regs.vf[16], b);
    vu0m_store(a, vu0_regs.vf[24]);
    vu0m_store(b, vu0_regs.vf[25]);
#endif
}

/* end = start */
static inline void atel_snd_end_is_start(void)
{
#if VU0_ASM
    __asm__ volatile("vaddx.xyzw $vf25, $vf24, $vf0x");
#else
    vu0_regs.vf[25] = vu0_regs.vf[24];
#endif
}

/* start.xyz = start.xyz * weights.x + end.xyz * weights.y, *out = start */
static inline void atel_snd_blend(const void *weights, void *out)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf26, 0(%0)\n\tvmulax.xyz ACC, $vf24, $vf26x\n\tvmaddy.xyz $vf24, $vf25, $vf26y\n\t"
                     "sqc2 $vf24, 0(%1)" : : "r"(weights), "r"(out) : "memory");
#else
    Vu0Vec w = vu0m_load(weights);

    vu0_regs.vf[24] = vu0m_addv(vu0m_scalev(vu0_regs.vf[24], w.f[0], 3), vu0m_scalev(vu0_regs.vf[25], w.f[1], 3), 3);
    vu0m_store(out, vu0_regs.vf[24]);
#endif
}

/* Start the square root for the distance to start: on x and z, or on x, y and z.
 * atel_snd_store_distance: out.x = the distance, the other lanes are squares that nobody reads */
static inline void atel_snd_distance_xz(void)
{
#if VU0_ASM
    __asm__ volatile("vmul.xyzw $vf26, $vf24, $vf24\n\tvaddz.x $vf26, $vf26, $vf26z\n\tvsqrt Q, $vf26x");
#else
    vu0_regs.vf[26] = vu0m_mulv(vu0_regs.vf[24], vu0_regs.vf[24], 4);
    vu0_regs.q = vu0m_sqrt(vu0_regs.vf[26].f[0] + vu0_regs.vf[26].f[2]);
#endif
}

static inline void atel_snd_distance_xyz(void)
{
#if VU0_ASM
    __asm__ volatile("vmul.xyzw $vf26, $vf24, $vf24\n\tvaddy.x $vf26, $vf26, $vf26y\n\tvaddz.x $vf26, $vf26, $vf26z\n\t"
                     "vsqrt Q, $vf26x");
#else
    vu0_regs.vf[26] = vu0m_mulv(vu0_regs.vf[24], vu0_regs.vf[24], 4);
    vu0_regs.q = vu0m_len3v(vu0_regs.vf[24]);
#endif
}

static inline void atel_snd_store_distance(void *out)
{
#if VU0_ASM
    __asm__ volatile("vwaitq\n\tvaddq.x $vf26, $vf0, Q\n\tsqc2 $vf26, 0(%0)" : : "r"(out) : "memory");
#else
    vu0_regs.vf[26].f[0] = vu0_regs.q;
    vu0m_store(out, vu0_regs.vf[26]);
#endif
}

#endif /* FFX_ATEL_VU0_H */
