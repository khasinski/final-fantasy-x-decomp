#ifndef FFX_MS_VU0_H
#define FFX_MS_VU0_H

/* VU0 helpers of the battle vector library (ms_1AC0B8.c): the asm that matches the original and the same operation in C.
 * The general ones are in vu0.h. Several operations are split, because the original has C code or other statements between
 * the parts. The registers carry the values:
 *   $vf4-$vf7   the rows of a matrix, or $vf4 a vector that is measured or normalised
 *   $vf6x       a factor for ms_store_scaled
 *   $vf8-$vf15  vectors before and after the matrix product */
#include "vu0.h"

/* $vf4-$vf7 = the rows of m */
static inline void ms_load_matrix(const void *m)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0x10(%0)\n\tlqc2 $vf6, 0x20(%0)\n\tlqc2 $vf7, 0x30(%0)" : : "r"(m) : "memory");
#else
    vu0m_load4(&vu0_regs.vf[4], m);
#endif
}

/* $vf<out> = matrix * $vf<in> */
#if VU0_ASM
#define MS_TRANSFORM(out, in) \
    __asm__ volatile("vmulax.xyzw ACC, $vf4, $vf" #in "x\n\tvmadday.xyzw ACC, $vf5, $vf" #in "y\n\t" \
                     "vmaddaz.xyzw ACC, $vf6, $vf" #in "z\n\tvmaddw.xyzw $vf" #out ", $vf7, $vf" #in "w")
#else
#define MS_TRANSFORM(out, in) \
    (vu0_regs.vf[out] = vu0m_xform(&vu0_regs.vf[4], vu0_regs.vf[in].f[0], vu0_regs.vf[in].f[1], vu0_regs.vf[in].f[2], \
                                   vu0_regs.vf[in].f[3]))
#endif

/* $vf4.xyz /= its length */
static inline void ms_normalize(void)
{
#if VU0_ASM
    __asm__ volatile("vmul.xyz $vf5, $vf4, $vf4\n\tvaddy.x $vf5, $vf5, $vf5y\n\tvaddz.x $vf5, $vf5, $vf5z\n\t"
                     "vrsqrt Q, $vf0w, $vf5x\n\tvwaitq\n\tvmulq.xyz $vf4, $vf4, Q");
#else
    vu0_regs.vf[4] = vu0m_normalizev(vu0_regs.vf[4]);
#endif
}

/* $vf4 = (a.xyz - b.xyz, a.w), $vf6x = scale */
static inline void ms_load_direction(const void *a, const void *b, float scale)
{
#if VU0_ASM
    u32 bits;

    __asm__ volatile("mfc1 %0, %1\n\tlqc2 $vf4, 0(%2)\n\tlqc2 $vf6, 0(%3)\n\tvsub.xyz $vf4, $vf4, $vf6\n\tqmtc2.ni %0, $vf6"
                     : "=&r"(bits) : "f"(scale), "r"(a), "r"(b) : "memory");
#else
    vu0_regs.vf[4] = vu0m_subv(vu0m_load(a), vu0m_load(b), 3);
    vu0_regs.vf[6].f[0] = scale;
#endif
}

/* dst = ($vf4.xyz * $vf6x, $vf4.w) */
static inline void ms_store_scaled(void *dst)
{
#if VU0_ASM
    __asm__ volatile("vmulx.xyz $vf4, $vf4, $vf6x\n\tsqc2 $vf4, 0(%0)" : : "r"(dst) : "memory");
#else
    vu0m_store(dst, vu0m_scalev(vu0_regs.vf[4], vu0_regs.vf[6].f[0], 3));
#endif
}

/* $vf4 = a - b on xyz, or on x and z */
#if VU0_ASM
#define MS_LOAD_DELTA(lanes, a, b) \
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf6, 0(%1)\n\tvsub." lanes " $vf4, $vf4, $vf6" : : "r"(a), "r"(b) : "memory")
#define MS_LOAD_DELTA_XYZ(a, b) MS_LOAD_DELTA("xyz", a, b)
#define MS_LOAD_DELTA_XZ(a, b) MS_LOAD_DELTA("xz", a, b)
#else
#define MS_LOAD_DELTA_XYZ(a, b) (vu0_regs.vf[4] = vu0m_subv(vu0m_load(a), vu0m_load(b), 3))
#define MS_LOAD_DELTA_XZ(a, b) MS_LOAD_DELTA_XYZ(a, b) /* y is not used */
#endif

/* length of $vf4.xyz, and of its x and z */
static inline float ms_length_xyz(void)
{
#if VU0_ASM
    float len;

    __asm__ volatile("vmul.xyz $vf5, $vf4, $vf4\n\tvaddy.x $vf5, $vf5, $vf5y\n\tvaddz.x $vf5, $vf5, $vf5z\n\tvsqrt Q, $vf5x\n\t"
                     "vwaitq\n\tvaddq.xyzw $vf5, $vf0, Q\n\tqmfc2.ni %0, $vf5" : "=r"(len));
    return len;
#else
    return vu0m_len3v(vu0_regs.vf[4]);
#endif
}

static inline float ms_length_xz(void)
{
#if VU0_ASM
    float len;

    __asm__ volatile("vmul.xz $vf5, $vf4, $vf4\n\tvaddz.x $vf5, $vf5, $vf5z\n\tvsqrt Q, $vf5x\n\t"
                     "vwaitq\n\tvaddq.xyzw $vf5, $vf0, Q\n\tqmfc2.ni %0, $vf5" : "=r"(len));
    return len;
#else
    Vu0Vec v = vu0_regs.vf[4];

    return vu0m_sqrt(v.f[0] * v.f[0] + v.f[2] * v.f[2]);
#endif
}

/* $vf8-$vf11 = a unit matrix with t + (0, 0, 0, 1) as its fourth row, and the store of these registers */
static inline void ms_load_translation(const void *t)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf12, 0(%0)\n\tvsub.xyzw $vf8, $vf8, $vf8\n\tvaddw.x $vf8, $vf0, $vf0w\n\t"
                     "vsub.xyzw $vf9, $vf9, $vf9\n\tvaddw.y $vf9, $vf0, $vf0w\n\tvsub.xyzw $vf10, $vf10, $vf10\n\t"
                     "vaddw.z $vf10, $vf0, $vf0w\n\tvadd.xyzw $vf11, $vf0, $vf12" : : "r"(t) : "memory");
#else
    vu0m_diagonal(&vu0_regs.vf[8], 1.0f, 1.0f, 1.0f);
    vu0_regs.vf[11] = vu0m_addv(vu0_regs.vf[11], vu0m_load(t), 4);
#endif
}

static inline void ms_store_translation(void *dst)
{
#if VU0_ASM
    __asm__ volatile("sqc2 $vf8, 0(%0)\n\tsqc2 $vf9, 0x10(%0)\n\tsqc2 $vf10, 0x20(%0)\n\tsqc2 $vf11, 0x30(%0)" : : "r"(dst) : "memory");
#else
    __builtin_memcpy(dst, &vu0_regs.vf[8], 4 * sizeof(Vu0Vec));
#endif
}

/* p = m * v, out = (p.xyz / p.w, p.w) */
static inline void ms_project_point(void *out, const void *m, const void *v)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0x10(%0)\n\tlqc2 $vf6, 0x20(%0)\n\tlqc2 $vf7, 0x30(%0)\n\t"
                     "lqc2 $vf8, 0(%1)\n\tvmulax.xyzw ACC, $vf4, $vf8x\n\tvmadday.xyzw ACC, $vf5, $vf8y\n\t"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n\tvmaddw.xyzw $vf12, $vf7, $vf8w\n\tvdiv Q, $vf0w, $vf12w\n\t"
                     "vwaitq\n\tvmulq.xyz $vf12, $vf12, Q\n\tsqc2 $vf12, 0(%2)"
                     : : "r"(m), "r"(v), "r"(out) : "memory");
#else
    Vu0Vec p;

    vu0m_apply(&p, m, v);
    vu0m_store(out, vu0m_scalev(p, vu0m_div(1.0f, p.f[3]), 3));
#endif
}

/* Turn the four rows of a matrix about one axis. s and t hold the coefficients in the lanes of the other two axes a and b:
 *   dst[i].a = s.a * src[i].a + t.a * src[i].b
 *   dst[i].b = s.b * src[i].a + t.b * src[i].b
 * The remaining lanes are copied. */
#if VU0_ASM
#define MS_ROTATE_ROW_INSNS(lanes, first, second, kept, row, out, off) \
    "vmula" first "." lanes " ACC, $vf8, $vf" row first "\n\tvmadd" second "." lanes " $vf" out ", $vf9, $vf" row second "\n\t" \
    "vmove." kept " $vf" out ", $vf" row "\n\tsqc2 $vf" out ", " off "(%3)\n\t"
#define MS_ROTATE_MATRIX(dst, src, s, t, lanes, first, second, kept) \
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0x10(%0)\n\tlqc2 $vf6, 0x20(%0)\n\tlqc2 $vf7, 0x30(%0)\n\t" \
                     "lqc2 $vf8, 0(%1)\n\tlqc2 $vf9, 0(%2)\n\t" \
                     MS_ROTATE_ROW_INSNS(lanes, first, second, kept, "4", "10", "0") \
                     MS_ROTATE_ROW_INSNS(lanes, first, second, kept, "5", "11", "0x10") \
                     MS_ROTATE_ROW_INSNS(lanes, first, second, kept, "6", "12", "0x20") \
                     MS_ROTATE_ROW_INSNS(lanes, first, second, kept, "7", "13", "0x30") \
                     : : "r"(src), "r"(s), "r"(t), "r"(dst) : "memory")
#define MS_ROTATE_MATRIX_X(dst, src, s, t) MS_ROTATE_MATRIX(dst, src, s, t, "yz", "y", "z", "xw")
#define MS_ROTATE_MATRIX_Y(dst, src, s, t) MS_ROTATE_MATRIX(dst, src, s, t, "xz", "x", "z", "yw")
#define MS_ROTATE_MATRIX_Z(dst, src, s, t) MS_ROTATE_MATRIX(dst, src, s, t, "xy", "x", "y", "zw")
#else
static inline void vu0m_ms_rotate_matrix(void *dst, const void *src, const float *s, const float *t, int a, int b)
{
    Vu0Vec row[4];
    int i;

    vu0m_load4(row, src);
    for (i = 0; i < 4; i++) {
        float x = row[i].f[a], y = row[i].f[b];

        row[i].f[a] = s[a] * x + t[a] * y;
        row[i].f[b] = s[b] * x + t[b] * y;
    }
    __builtin_memcpy(dst, row, sizeof(row));
}
#define MS_ROTATE_MATRIX_X(dst, src, s, t) vu0m_ms_rotate_matrix(dst, src, (const float *)(s), (const float *)(t), 1, 2)
#define MS_ROTATE_MATRIX_Y(dst, src, s, t) vu0m_ms_rotate_matrix(dst, src, (const float *)(s), (const float *)(t), 0, 2)
#define MS_ROTATE_MATRIX_Z(dst, src, s, t) vu0m_ms_rotate_matrix(dst, src, (const float *)(s), (const float *)(t), 0, 1)
#endif

/* $vf7 = (yaw.x * pitch.x, pitch.y, yaw.z * pitch.x, 0) * r: polar coordinates to a vector.
 * pitch = (cos, sin, -, -), yaw = (cos, -, sin, -). ms_add_origin then adds o.xyz. */
static inline void ms_polar_to_vector(const void *pitch, const void *yaw, float r)
{
#if VU0_ASM
    int bits;

    __asm__ volatile("mfc1 %0, %1\n\tlqc2 $vf4, 0(%2)\n\tvsub.zw $vf4, $vf4, $vf4\n\tlqc2 $vf5, 0(%3)\n\t"
                     "vmulx.xz $vf6, $vf5, $vf4x\n\tvmove.yw $vf6, $vf4\n\tqmtc2.ni %0, $vf8\n\tvmulx.xyzw $vf7, $vf6, $vf8x"
                     : "=&r"(bits) : "f"(r), "r"(pitch), "r"(yaw) : "memory");
#else
    Vu0Vec p = vu0m_load(pitch), y = vu0m_load(yaw);

    vu0_regs.vf[7] = vu0m_scalev(vu0m_vec(y.f[0] * p.f[0], p.f[1], y.f[2] * p.f[0], 0.0f), r, 4);
#endif
}

static inline void ms_add_origin(const void *o)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf8, 0(%0)\n\tvadd.xyz $vf7, $vf7, $vf8" : : "r"(o) : "memory");
#else
    vu0_regs.vf[7] = vu0m_addv(vu0_regs.vf[7], vu0m_load(o), 3);
#endif
}

/* $vf6 -= o */
static inline void ms_sub_origin(const void *o)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf5, 0(%0)\n\tvsub.xyzw $vf6, $vf6, $vf5" : : "r"(o) : "memory");
#else
    vu0_regs.vf[6] = vu0m_subv(vu0_regs.vf[6], vu0m_load(o), 4);
#endif
}

/* v = $vf6, len.x = length of v.xyz, len.y = length of v.x and v.z (len.zw are left over from earlier code) */
static inline void ms_store_vector_lengths(void *v, void *len)
{
#if VU0_ASM
    __asm__ volatile("sqc2 $vf6, 0(%0)\n\tvmul.xyz $vf7, $vf6, $vf6\n\tvmove.xz $vf8, $vf7\n\tvaddy.x $vf7, $vf7, $vf7y\n\t"
                     "vaddz.x $vf7, $vf7, $vf7z\n\tvsqrt Q, $vf7x\n\tvaddz.x $vf8, $vf8, $vf8z\n\tvwaitq\n\t"
                     "vaddq.x $vf9, $vf0, Q\n\tvsqrt Q, $vf8x\n\tvwaitq\n\tvaddq.y $vf9, $vf0, Q\n\tsqc2 $vf9, 0(%1)"
                     : : "r"(v), "r"(len) : "memory");
#else
    Vu0Vec a = vu0_regs.vf[6];

    vu0m_store(v, a);
    vu0m_store(len, vu0m_vec(vu0m_len3v(a), vu0m_sqrt(a.f[0] * a.f[0] + a.f[2] * a.f[2]), 0.0f, 0.0f));
#endif
}

/* Scale about a centre: $vf1 = v and $vf3 = factors, $vf1 -= centre, v = $vf1 * $vf3 + centre.
 * Without a centre the original evidently meant to use $vf0, but its vmove has the operands swapped and does nothing: the
 * centre is then what was left in $vf2. No caller does that. */
static inline void ms_scale_load(const void *v, const void *factors)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf1, 0(%0)\n\tvmove.xyzw $vf0, $vf2\n\tlqc2 $vf3, 0(%1)" : : "r"(v), "r"(factors) : "memory");
#else
    vu0_regs.vf[1] = vu0m_load(v);
    vu0_regs.vf[3] = vu0m_load(factors);
#endif
}

static inline void ms_scale_sub_center(const void *center)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf2, 0(%0)\n\tvsub.xyzw $vf1, $vf1, $vf2" : : "r"(center) : "memory");
#else
    vu0_regs.vf[2] = vu0m_load(center);
    vu0_regs.vf[1] = vu0m_subv(vu0_regs.vf[1], vu0_regs.vf[2], 4);
#endif
}

static inline void ms_scale_store(void *v)
{
#if VU0_ASM
    __asm__ volatile("vmul.xyzw $vf1, $vf1, $vf3\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(v) : "memory");
#else
    vu0m_store(v, vu0m_addv(vu0m_mulv(vu0_regs.vf[1], vu0_regs.vf[3], 4), vu0_regs.vf[2], 4));
#endif
}

/* v *= s, four lanes */
static inline void ms_scale_xyzw(void *v, float s)
{
#if VU0_ASM
    u32 bits;

    __asm__ volatile("mfc1 %0, %1\n\tlqc2 $vf1, 0(%2)\n\tqmtc2.ni %0, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%2)"
                     : "=&r"(bits) : "f"(s), "r"(v) : "memory");
#else
    vu0m_scale(v, v, s, 4);
#endif
}

/* v /= s, four lanes */
static inline void ms_div_xyzw(void *v, float s)
{
#if VU0_ASM
    u32 bits;

    __asm__ volatile("mfc1 %0, %1\n\tlqc2 $vf1, 0(%2)\n\tqmtc2.ni %0, $vf2\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\t"
                     "vmulq.xyzw $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%2)"
                     : "=&r"(bits) : "f"(s), "r"(v) : "memory");
#else
    vu0m_scale(v, v, vu0m_div(1.0f, s), 4);
#endif
}

/* dst.xyz = a x b (dst.w is left over from earlier code) */
static inline void ms_cross(void *dst, const void *a, const void *b)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0(%2)\n\tvopmula.xyz ACC, $vf4, $vf5\n\tvopmsub.xyz $vf6, $vf5, $vf4\n\t"
                     "sqc2 $vf6, 0(%1)" : : "r"(a), "r"(dst), "r"(b) : "memory");
#else
    vu0m_store(dst, vu0m_crossv(vu0m_load(a), vu0m_load(b)));
#endif
}

/* World to camera matrix of a camera at eye that looks at at:
 *   front = at - eye, side = front x up, top = front x side, each scaled to length 1
 *   dst[i] = (side[i], top[i], front[i], 0) for i = x, y, z, and dst[3] = (-eye turned by these axes, 1)
 * The result is then rolled about the view axis: MS_ROTATE_MATRIX_Z with s and t. */
static inline void ms_look_at(void *dst, const void *eye, const void *at, const void *up, const void *s, const void *t)
{
#if VU0_ASM
#define MS_UNIT_INSNS(v) \
    "vmul.xyz $vf7, " v ", " v "\n\tvaddy.x $vf7, $vf7, $vf7y\n\tvaddz.x $vf7, $vf7, $vf7z\n\t" \
    "vrsqrt Q, $vf0w, $vf7x\n\tvwaitq\n\tvmulq.xyz " v ", " v ", Q\n\t"
#define MS_ROLL_ROW_INSNS(row, out, off) \
    "vmulax.xy ACC, $vf4, " row "x\n\tvmaddy.xy " out ", $vf5, " row "y\n\tvmove.zw " out ", " row "\n\tsqc2 " out ", " off "(%5)\n\t"
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0(%1)\n\tlqc2 $vf8, 0(%2)\n\tvsub.xyz $vf6, $vf5, $vf4\n\t"
                     MS_UNIT_INSNS("$vf6")
                     "vopmula.xyz ACC, $vf6, $vf8\n\tvopmsub.xyz $vf9, $vf8, $vf6\n\t"
                     MS_UNIT_INSNS("$vf9")
                     "vopmula.xyz ACC, $vf6, $vf9\n\tvopmsub.xyz $vf10, $vf9, $vf6\n\t"
                     MS_UNIT_INSNS("$vf10")
                     "vsub.w $vf6, $vf6, $vf6\n\tvsub.w $vf9, $vf9, $vf9\n\tvsub.w $vf10, $vf10, $vf10\n\t"
                     "vmove.xyzw $vf7, $vf9\n\tvmove.xyzw $vf8, $vf10\n\t"
                     "vaddx.y $vf9, $vf0, $vf10x\n\tvaddx.z $vf9, $vf0, $vf6x\n\t"
                     "vaddy.x $vf10, $vf0, $vf7y\n\tvaddy.z $vf10, $vf0, $vf6y\n\t"
                     "vaddz.x $vf6, $vf0, $vf7z\n\tvaddz.y $vf6, $vf0, $vf8z\n\t"
                     "vmulax.xyzw ACC, $vf9, $vf4x\n\tvmadday.xyzw ACC, $vf10, $vf4y\n\tvmaddz.xyzw $vf11, $vf6, $vf4z\n\t"
                     "vsub.xyz $vf12, $vf0, $vf11\n\tvmove.w $vf12, $vf0\n\tlqc2 $vf4, 0(%3)\n\tlqc2 $vf5, 0(%4)\n\t"
                     MS_ROLL_ROW_INSNS("$vf9", "$vf8", "0") MS_ROLL_ROW_INSNS("$vf10", "$vf9", "0x10")
                     MS_ROLL_ROW_INSNS("$vf6", "$vf10", "0x20") MS_ROLL_ROW_INSNS("$vf12", "$vf11", "0x30")
                     : : "r"(eye), "r"(at), "r"(up), "r"(s), "r"(t), "r"(dst) : "memory");
#else
    Vu0Vec e = vu0m_load(eye), front, side, top, m[4];
    int i;

    front = vu0m_normalizev(vu0m_subv(vu0m_load(at), e, 3));
    side = vu0m_normalizev(vu0m_crossv(front, vu0m_load(up)));
    top = vu0m_normalizev(vu0m_crossv(front, side));
    for (i = 0; i < 3; i++) {
        m[i] = vu0m_vec(side.f[i], top.f[i], front.f[i], 0.0f);
    }
    m[3] = vu0m_vec(-vu0m_dot3v(side, e), -vu0m_dot3v(top, e), -vu0m_dot3v(front, e), 1.0f);
    MS_ROTATE_MATRIX_Z(dst, m, s, t);
#endif
}

/* Camera to screen matrix. sx = scale.x * scale.w * aspect.z / viewport.z, sy = scale.y * scale.w * aspect.w / viewport.w:
 *   dst[0] = (sx, 0, 0, 0)
 *   dst[1] = (0, sy, 0, 0)
 *   dst[2] = (origin.xy + center.xy + offset.xy - viewport.xy, origin.z, 1)
 *   dst[3] = (0, 0, scale.z, 0) */
static inline void ms_screen_matrix(void *dst, const void *scale, const void *origin, const void *center,
                                    const void *viewport, const void *aspect, const void *offset)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0(%1)\n\tlqc2 $vf6, 0(%2)\n\tlqc2 $vf7, 0(%3)\n\tlqc2 $vf8, 0(%4)\n\t"
                     "lqc2 $vf9, 0(%5)\n\tvadd.xy $vf5, $vf5, $vf6\n\tvadd.xy $vf5, $vf5, $vf9\n\tvsub.xy $vf5, $vf5, $vf7\n\t"
                     "vmulw.xy $vf4, $vf4, $vf4w\n\tvmulz.x $vf4, $vf4, $vf8z\n\tvmulw.y $vf4, $vf4, $vf8w\n\t"
                     "vdiv Q, $vf4x, $vf7z\n\tvwaitq\n\tvaddq.x $vf4, $vf0, Q\n\tvdiv Q, $vf4y, $vf7w\n\tvwaitq\n\t"
                     "vaddq.y $vf4, $vf0, Q\n\tvmove.xyz $vf1, $vf0\n\tvsub.w $vf1, $vf1, $vf1\n\tvmove.yzw $vf2, $vf1\n\t"
                     "vmove.x $vf2, $vf4\n\tsqc2 $vf2, 0(%6)\n\tvmove.xzw $vf3, $vf1\n\tvmove.y $vf3, $vf4\n\t"
                     "sqc2 $vf3, 0x10(%6)\n\tvmove.w $vf5, $vf0\n\tsqc2 $vf5, 0x20(%6)\n\tvmove.xyw $vf4, $vf1\n\t"
                     "sqc2 $vf4, 0x30(%6)"
                     : : "r"(scale), "r"(origin), "r"(center), "r"(viewport), "r"(aspect), "r"(offset), "r"(dst) : "memory");
#else
    Vu0Vec s = vu0m_load(scale), view = vu0m_load(viewport), a = vu0m_load(aspect), o = vu0m_load(origin), *row = dst;

    o = vu0m_subv(vu0m_addv(vu0m_addv(o, vu0m_load(center), 2), vu0m_load(offset), 2), view, 2);
    vu0m_store(&row[0], vu0m_vec(vu0m_div(s.f[0] * s.f[3] * a.f[2], view.f[2]), 0.0f, 0.0f, 0.0f));
    vu0m_store(&row[1], vu0m_vec(0.0f, vu0m_div(s.f[1] * s.f[3] * a.f[3], view.f[3]), 0.0f, 0.0f));
    vu0m_store(&row[2], vu0m_vec(o.f[0], o.f[1], o.f[2], 1.0f));
    vu0m_store(&row[3], vu0m_vec(0.0f, 0.0f, s.f[2], 0.0f));
#endif
}

#endif /* FFX_MS_VU0_H */
