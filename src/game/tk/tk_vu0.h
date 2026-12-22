#ifndef FFX_TK_VU0_H
#define FFX_TK_VU0_H

/* VU0 helpers of the spline and segment functions in tk_2D41A8.c. The general ones are in vu0.h. */
#include "vu0.h"

/* out = p[0] * w.x + p[1] * w.y + p[2] * w.z (+ p[3] * w.w), all four lanes: a point of a spline from its control points
 * and their weights. The _tangent forms scale xyz of the result to length 1 and set its w to 1. */
#if VU0_ASM
#define TK_SPLINE3_INSNS \
    "lqc2 $vf4, 0(%0)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0x10(%1)\n\tlqc2 $vf3, 0x20(%1)\n\t" \
    "vmulax.xyzw ACC, $vf1, $vf4x\n\tvmadday.xyzw ACC, $vf2, $vf4y\n\tvmaddz.xyzw $vf5, $vf3, $vf4z\n\t"
#define TK_SPLINE4_INSNS \
    "lqc2 $vf5, 0(%0)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0x10(%1)\n\tlqc2 $vf3, 0x20(%1)\n\tlqc2 $vf4, 0x30(%1)\n\t" \
    "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\t" \
    "vmaddw.xyzw $vf6, $vf4, $vf5w\n\t"
#define TK_UNIT_XYZ1_INSNS(out, v) \
    "vmul.xyzw " out ", " v ", " v "\n\tvaddy.x " out ", " out ", " out "y\n\tvaddz.x " out ", " out ", " out "z\n\t" \
    "vrsqrt Q, $vf0w, " out "x\n\tvwaitq\n\tvmulq.xyz " out ", " v ", Q\n\tvaddx.w " out ", $vf0, $vf0x\n\t"
#else
static inline Vu0Vec vu0m_tk_spline(const void *w, const void *p, int count)
{
    Vu0Vec row[4], t = vu0m_load(w);

    row[3] = vu0m_vec(0.0f, 0.0f, 0.0f, 0.0f);
    __builtin_memcpy(row, p, count * sizeof(row[0]));
    return vu0m_xform(row, t.f[0], t.f[1], t.f[2], count == 4 ? t.f[3] : 0.0f);
}

static inline void vu0m_tk_store_unit(void *out, Vu0Vec v)
{
    v = vu0m_normalizev(v);
    v.f[3] = 1.0f;
    vu0m_store(out, v);
}
#endif

static inline void tk_spline3_point(void *out, const void *w, const void *p)
{
#if VU0_ASM
    __asm__ volatile(TK_SPLINE3_INSNS "sqc2 $vf5, 0(%2)" : : "r"(w), "r"(p), "r"(out) : "memory");
#else
    vu0m_store(out, vu0m_tk_spline(w, p, 3));
#endif
}

static inline void tk_spline3_tangent(void *out, const void *w, const void *p)
{
#if VU0_ASM
    __asm__ volatile(TK_SPLINE3_INSNS TK_UNIT_XYZ1_INSNS("$vf6", "$vf5") "sqc2 $vf6, 0(%2)"
                     : : "r"(w), "r"(p), "r"(out) : "memory");
#else
    vu0m_tk_store_unit(out, vu0m_tk_spline(w, p, 3));
#endif
}

static inline void tk_spline4_point(void *out, const void *w, const void *p)
{
#if VU0_ASM
    __asm__ volatile(TK_SPLINE4_INSNS "sqc2 $vf6, 0(%2)" : : "r"(w), "r"(p), "r"(out) : "memory");
#else
    vu0m_store(out, vu0m_tk_spline(w, p, 4));
#endif
}

static inline void tk_spline4_tangent(void *out, const void *w, const void *p)
{
#if VU0_ASM
    __asm__ volatile(TK_SPLINE4_INSNS TK_UNIT_XYZ1_INSNS("$vf7", "$vf6") "sqc2 $vf7, 0(%2)"
                     : : "r"(w), "r"(p), "r"(out) : "memory");
#else
    vu0m_tk_store_unit(out, vu0m_tk_spline(w, p, 4));
#endif
}

/* The point of the segment a..b nearest to p, as a parameter from 0 (a) to 1 (b). $vf4 = p, $vf5 = a, $vf6 = b.
 * tk_segment_measure: $vf7 = b - a, $vf8 = a - p, $vf9x = |b - a|^2. tk_segment_begin loads the points, does the same and
 * stores $vf9 to out.
 * tk_segment_parameter: out.x = -dot($vf7, $vf8) / |b - a|^2, limited to 0..1. The other lanes of out are not used. */
#if VU0_ASM
#define TK_SEGMENT_INSNS \
    "vsub.xyz $vf7, $vf6, $vf5\n\tvsub.xyz $vf8, $vf5, $vf4\n\tvmul.xyz $vf9, $vf7, $vf7\n\t" \
    "vaddy.x $vf9, $vf9, $vf9y\n\tvaddz.x $vf9, $vf9, $vf9z\n\t"
#endif
static inline void tk_segment_measure(void)
{
#if VU0_ASM
    __asm__ volatile(TK_SEGMENT_INSNS);
#else
    Vu0Vec *vf = vu0_regs.vf;

    vf[7] = vu0m_subv(vf[6], vf[5], 3);
    vf[8] = vu0m_subv(vf[5], vf[4], 3);
    vf[9] = vu0m_mulv(vf[7], vf[7], 3);
    vf[9].f[0] = vu0m_dot3v(vf[7], vf[7]);
#endif
}

static inline void tk_segment_begin(const void *p, const void *a, const void *b, void *out)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0(%1)\n\tlqc2 $vf6, 0(%2)\n\t" TK_SEGMENT_INSNS "sqc2 $vf9, 0(%3)"
                     : : "r"(p), "r"(a), "r"(b), "r"(out) : "memory");
#else
    vu0_regs.vf[4] = vu0m_load(p);
    vu0_regs.vf[5] = vu0m_load(a);
    vu0_regs.vf[6] = vu0m_load(b);
    tk_segment_measure();
    vu0m_store(out, vu0_regs.vf[9]);
#endif
}

static inline void tk_segment_parameter(void *out)
{
#if VU0_ASM
    __asm__ volatile("vdiv Q, $vf0w, $vf9x\n\tvmul.xyz $vf9, $vf7, $vf8\n\tvaddy.x $vf9, $vf9, $vf9y\n\t"
                     "vaddz.x $vf9, $vf9, $vf9z\n\tvwaitq\n\tvmulq.x $vf9, $vf9, Q\n\tvsub.x $vf9, $vf0, $vf9\n\t"
                     "vminiw.x $vf9, $vf9, $vf0w\n\tvmaxx.x $vf9, $vf9, $vf0x\n\tsqc2 $vf9, 0(%0)"
                     : : "r"(out) : "memory");
#else
    Vu0Vec v = vu0m_mulv(vu0_regs.vf[7], vu0_regs.vf[8], 3);

    v.f[0] = -vu0m_clamp(vu0m_dot3v(vu0_regs.vf[7], vu0_regs.vf[8]) * vu0m_div(1.0f, vu0_regs.vf[9].f[0]));
    vu0m_store(out, vu0m_clampv(v, 0.0f, 1.0f, 1));
#endif
}

#endif /* FFX_TK_VU0_H */
