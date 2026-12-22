#ifndef FFX_VU0_LIB_H
#define FFX_VU0_LIB_H

/* The bodies of the libvu0 functions (src/game/platform/ffx_2DCE38.c, sceVu0ApplyMatrix in ffx_2DC7D8.c): one helper per
 * function, because the original library functions are asm as a whole (docs/ASM_POLICY.md section 5).
 * A matrix is four rows of four floats and m * v is m[0] * v.x + m[1] * v.y + m[2] * v.z + m[3] * v.w. */

#include "vu0.h"

/* dst = m * v */
static inline void libvu0_apply_matrix(void *dst, const void *matrix, const void *src)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0x10(%0)\n\tlqc2 $vf6, 0x20(%0)\n\tlqc2 $vf7, 0x30(%0)\n\t"
                     "lqc2 $vf8, 0(%1)\n\tvmulax.xyzw ACC, $vf4, $vf8x\n\tvmadday.xyzw ACC, $vf5, $vf8y\n\t"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n\tvmaddw.xyzw $vf9, $vf7, $vf8w\n\tsqc2 $vf9, 0(%2)"
                     : : "r"(matrix), "r"(src), "r"(dst) : "memory");
#else
    vu0m_apply(dst, matrix, src);
#endif
}

/* dst = left * right, a loop over the rows of right */
static inline void libvu0_mul_matrix(void *dst, const void *left, const void *right)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%1)\n\tlqc2 $vf5, 0x10(%1)\n\tlqc2 $vf6, 0x20(%1)\n\tlqc2 $vf7, 0x30(%1)\n\t"
                     "addiu $7, $0, 4\n\t1:\n\tlqc2 $vf8, 0(%2)\n\tvmulax.xyzw ACC, $vf4, $vf8x\n\t"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n\tvmaddaz.xyzw ACC, $vf6, $vf8z\n\t"
                     "vmaddw.xyzw $vf9, $vf7, $vf8w\n\tsqc2 $vf9, 0(%0)\n\taddi $7, $7, -1\n\taddi %2, %2, 16\n\t"
                     "addi %0, %0, 16\n\tbne $0, $7, 1b"
                     : "+r"(dst), "+r"(left), "+r"(right) : : "$7", "memory");
#else
    vu0m_mul_matrix(dst, left, right);
#endif
}

/* dst.xyz = lhs x rhs, dst.w = 0 */
static inline void libvu0_cross(void *dst, const void *lhs, const void *rhs)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0(%1)\n\tvopmula.xyz ACC, $vf4, $vf5\n\t"
                     "vopmsub.xyz $vf6, $vf5, $vf4\n\tvsub.w $vf6, $vf6, $vf6\n\tsqc2 $vf6, 0(%2)"
                     : : "r"(lhs), "r"(rhs), "r"(dst) : "memory");
#else
    vu0m_store(dst, vu0m_crossv(vu0m_load(lhs), vu0m_load(rhs)));
#endif
}

/* dot product of the xyz, one statement per instruction */
static inline float libvu0_dot(const void *lhs, const void *rhs)
{
#if VU0_ASM
    float r;

    __asm__ volatile("lqc2 $vf4, 0(%0)" : : "r"(lhs) : "memory");
    __asm__ volatile("lqc2 $vf5, 0(%0)" : : "r"(rhs) : "memory");
    __asm__ volatile("vmul.xyz $vf5, $vf4, $vf5");
    __asm__ volatile("vaddy.x $vf5, $vf5, $vf5y");
    __asm__ volatile("vaddz.x $vf5, $vf5, $vf5z");
    __asm__ volatile("qmfc2.ni %0, $vf5" : "=r"(r));
    __asm__ volatile("nop");
    return r;
#else
    return vu0m_dot3(lhs, rhs);
#endif
}

/* dst.xyz = src.xyz / |src.xyz|, dst.w = 0 */
static inline void libvu0_normalize(void *dst, const void *src)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tvmul.xyz $vf5, $vf4, $vf4\n\tvaddy.x $vf5, $vf5, $vf5y\n\t"
                     "vaddz.x $vf5, $vf5, $vf5z\n\tvsqrt Q, $vf5x\n\tvwaitq\n\tvaddq.x $vf5, $vf0, Q\n\t"
                     "vdiv Q, $vf0w, $vf5x\n\tvsub.xyzw $vf6, $vf0, $vf0\n\tvwaitq\n\tvmulq.xyz $vf6, $vf4, Q\n\t"
                     "sqc2 $vf6, 0(%1)"
                     : : "r"(src), "r"(dst) : "memory");
#else
    Vu0Vec v = vu0m_load(src);

    v = vu0m_scalev(v, vu0m_div(1.0f, vu0m_len3v(v)), 3);
    v.f[3] = 0.0f;
    vu0m_store(dst, v);
#endif
}

/* dst = transposed src */
static inline void libvu0_transpose(void *dst, const void *src)
{
#if VU0_ASM
    __asm__ volatile("lq $8, 0(%1)\n\tlq $9, 0x10(%1)\n\tlq $10, 0x20(%1)\n\tlq $11, 0x30(%1)\n\tpextlw $12, $9, $8\n\t"
                     "pextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\tpcpyld $8, $14, $12\n\t"
                     "pcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\tpcpyud $11, $13, $15\n\tsq $8, 0(%0)\n\t"
                     "sq $9, 0x10(%0)\n\tsq $10, 0x20(%0)\n\tsq $11, 0x30(%0)"
                     : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
#else
    Vu0Vec in[4], out[4];
    int i, j;

    vu0m_load4(in, src);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            out[i].u[j] = in[j].u[i];
        }
    }
    __builtin_memcpy(dst, out, sizeof(out));
#endif
}

/* inverse of a rotation and translation: the 3x3 part transposed, w of the first three rows 0,
 * dst[3] = (-(transposed * src[3].xyz), src[3].w) */
static inline void libvu0_inverse_rigid(void *dst, const void *src)
{
#if VU0_ASM
    __asm__ volatile("lq $8, 0(%1)\n\tlq $9, 0x10(%1)\n\tlq $10, 0x20(%1)\n\tlqc2 $vf4, 0x30(%1)\n\t"
                     "vmove.xyzw $vf5, $vf4\n\tvsub.xyz $vf4, $vf4, $vf4\n\tvmove.xyzw $vf9, $vf4\n\t"
                     "qmfc2.ni $11, $vf4\n\tpextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\t"
                     "pextuw $15, $11, $10\n\tpcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
                     "qmtc2.ni $8, $vf6\n\tqmtc2.ni $9, $vf7\n\tqmtc2.ni $10, $vf8\n\tvmulax.xyz ACC, $vf6, $vf5x\n\t"
                     "vmadday.xyz ACC, $vf7, $vf5y\n\tvmaddz.xyz $vf4, $vf8, $vf5z\n\tvsub.xyz $vf4, $vf9, $vf4\n\t"
                     "sq $8, 0(%0)\n\tsq $9, 0x10(%0)\n\tsq $10, 0x20(%0)\n\tsqc2 $vf4, 0x30(%0)"
                     : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
#else
    Vu0Vec in[4], out[4], t;
    int i, j;

    vu0m_load4(in, src);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            out[i].u[j] = in[j].u[i];
        }
        out[i].f[3] = 0.0f;
    }
    out[3] = vu0m_vec(0.0f, 0.0f, 0.0f, 0.0f);
    t = vu0m_vec(0.0f, 0.0f, 0.0f, in[3].f[3]);
    out[3] = vu0m_subv(t, vu0m_xform(out, in[3].f[0], in[3].f[1], in[3].f[2], 0.0f), 3);
    __builtin_memcpy(dst, out, sizeof(out));
#endif
}

/* dst = src / divisor on four lanes, and on xyz */
static inline void libvu0_div(void *dst, const void *src, float divisor)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2.ni $8, $vf5\n\tvdiv Q, $vf0w, $vf5x\n\tvwaitq\n\t"
                     "vmulq.xyzw $vf4, $vf4, Q\n\tsqc2 $vf4, 0(%2)"
                     : : "r"(src), "f"(divisor), "r"(dst) : "$8", "memory");
#else
    vu0m_scale(dst, src, vu0m_div(1.0f, divisor), 4);
#endif
}

static inline void libvu0_div_xyz(void *dst, const void *src, float divisor)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2.ni $8, $vf5\n\tvdiv Q, $vf0w, $vf5x\n\tvwaitq\n\t"
                     "vmulq.xyz $vf4, $vf4, Q\n\tsqc2 $vf4, 0(%2)"
                     : : "r"(src), "f"(divisor), "r"(dst) : "$8", "memory");
#else
    vu0m_scale(dst, src, vu0m_div(1.0f, divisor), 3);
#endif
}

/* dst = lhs * weight + rhs * (1 - weight) on four lanes, and on xyz with dst.w = lhs.w */
static inline void libvu0_lerp(void *dst, const void *lhs, const void *rhs, float weight)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2.ni $8, $vf6\n\t"
                     "vaddw.x $vf7, $vf0, $vf0w\n\tvsub.x $vf8, $vf7, $vf6\n\tvmulax.xyzw ACC, $vf4, $vf6x\n\t"
                     "vmaddx.xyzw $vf9, $vf5, $vf8x\n\tsqc2 $vf9, 0(%3)"
                     : : "r"(lhs), "r"(rhs), "f"(weight), "r"(dst) : "$8", "memory");
#else
    Vu0Vec a = vu0m_load(lhs), b = vu0m_load(rhs);

    vu0m_store(dst, vu0m_addv(vu0m_scalev(a, weight, 4), vu0m_scalev(b, 1.0f - weight, 4), 4));
#endif
}

static inline void libvu0_lerp_xyz(void *dst, const void *lhs, const void *rhs, float weight)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2.ni $8, $vf6\n\tvmove.w $vf9, $vf4\n\t"
                     "vaddw.x $vf7, $vf0, $vf0w\n\tvsub.x $vf8, $vf7, $vf6\n\tvmulax.xyz ACC, $vf4, $vf6x\n\t"
                     "vmaddx.xyz $vf9, $vf5, $vf8x\n\tsqc2 $vf9, 0(%3)"
                     : : "r"(lhs), "r"(rhs), "f"(weight), "r"(dst) : "$8", "memory");
#else
    Vu0Vec a = vu0m_load(lhs), b = vu0m_load(rhs);

    vu0m_store(dst, vu0m_addv(vu0m_scalev(a, weight, 3), vu0m_scalev(b, 1.0f - weight, 3), 3));
#endif
}

/* dst = lhs + rhs, lhs - rhs, lhs * rhs, src * scale on four lanes */
static inline void libvu0_add(void *dst, const void *lhs, const void *rhs)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0(%1)\n\tvadd.xyzw $vf6, $vf4, $vf5\n\tsqc2 $vf6, 0(%2)"
                     : : "r"(lhs), "r"(rhs), "r"(dst) : "memory");
#else
    vu0m_add(dst, lhs, rhs, 4);
#endif
}

static inline void libvu0_sub(void *dst, const void *lhs, const void *rhs)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0(%1)\n\tvsub.xyzw $vf6, $vf4, $vf5\n\tsqc2 $vf6, 0(%2)"
                     : : "r"(lhs), "r"(rhs), "r"(dst) : "memory");
#else
    vu0m_sub(dst, lhs, rhs, 4);
#endif
}

static inline void libvu0_mul(void *dst, const void *lhs, const void *rhs)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tlqc2 $vf5, 0(%1)\n\tvmul.xyzw $vf6, $vf4, $vf5\n\tsqc2 $vf6, 0(%2)"
                     : : "r"(lhs), "r"(rhs), "r"(dst) : "memory");
#else
    vu0m_mul(dst, lhs, rhs, 4);
#endif
}

static inline void libvu0_scale(void *dst, const void *src, float scale)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2.ni $8, $vf5\n\tvmulx.xyzw $vf6, $vf4, $vf5x\n\t"
                     "sqc2 $vf6, 0(%2)"
                     : : "r"(src), "f"(scale), "r"(dst) : "$8", "memory");
#else
    vu0m_scale(dst, src, scale, 4);
#endif
}

/* dst.xyz = src.xyz * scale, dst.w = src.w */
static inline void libvu0_scale_xyz(void *dst, const void *src, float scale)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2.ni $8, $vf5\n\tvmulx.xyz $vf4, $vf4, $vf5x\n\t"
                     "sqc2 $vf4, 0(%2)"
                     : : "r"(src), "f"(scale), "r"(dst) : "$8", "memory");
#else
    vu0m_scale(dst, src, scale, 3);
#endif
}

/* dst = src with offset.xyz added to its last row */
static inline void libvu0_translate(void *dst, const void *src, const void *offset)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%2)\n\tlqc2 $vf5, 0x30(%1)\n\tlq $7, 0(%1)\n\tlq $8, 0x10(%1)\n\tlq $9, 0x20(%1)\n\t"
                     "vadd.xyz $vf5, $vf5, $vf4\n\tsq $7, 0(%0)\n\tsq $8, 0x10(%0)\n\tsq $9, 0x20(%0)\n\t"
                     "sqc2 $vf5, 0x30(%0)"
                     : : "r"(dst), "r"(src), "r"(offset) : "$7", "$8", "$9", "memory");
#else
    Vu0Vec row[4];

    vu0m_load4(row, src);
    row[3] = vu0m_addv(row[3], vu0m_load(offset), 3);
    __builtin_memcpy(dst, row, sizeof(row));
#endif
}

/* copies one vector, four vectors (lq/sq) */
static inline void libvu0_copy_vector(void *pa, const void *pb)
{
#if VU0_ASM
    __asm__ volatile("lq $6, 0(%1)\n\tsq $6, 0(%0)" : : "r"(pa), "r"(pb) : "$6", "memory");
#else
    vu0m_copy(pa, pb);
#endif
}

static inline void libvu0_copy_matrix(void *pa, const void *pb)
{
#if VU0_ASM
    __asm__ volatile("lq $6, 0(%1)\n\tlq $7, 0x10(%1)\n\tlq $8, 0x20(%1)\n\tlq $9, 0x30(%1)\n\tsq $6, 0(%0)\n\t"
                     "sq $7, 0x10(%0)\n\tsq $8, 0x20(%0)\n\tsq $9, 0x30(%0)"
                     : : "r"(pa), "r"(pb) : "$6", "$7", "$8", "$9", "memory");
#else
    Vu0Vec row[4];

    vu0m_load4(row, pb);
    __builtin_memcpy(pa, row, sizeof(row));
#endif
}

/* float -> integer with 4 or 0 fraction bits, and back */
static inline void libvu0_ftoi4(void *dst, const void *src)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tvftoi4.xyzw $vf5, $vf4\n\tsqc2 $vf5, 0(%1)" : : "r"(src), "r"(dst) : "memory");
#else
    vu0m_store_ftoi(dst, src, 4);
#endif
}

static inline void libvu0_ftoi0(void *dst, const void *src)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tvftoi0.xyzw $vf5, $vf4\n\tsqc2 $vf5, 0(%1)" : : "r"(src), "r"(dst) : "memory");
#else
    vu0m_store_ftoi(dst, src, 0);
#endif
}

static inline void libvu0_itof4(void *dst, const void *src)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tvitof4.xyzw $vf5, $vf4\n\tsqc2 $vf5, 0(%1)" : : "r"(src), "r"(dst) : "memory");
#else
    vu0m_store(dst, vu0m_itofv(vu0m_load(src), 4, 4));
#endif
}

static inline void libvu0_itof0(void *dst, const void *src)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%0)\n\tvitof0.xyzw $vf5, $vf4\n\tsqc2 $vf5, 0(%1)" : : "r"(src), "r"(dst) : "memory");
#else
    vu0m_store(dst, vu0m_itofv(vu0m_load(src), 0, 4));
#endif
}

/* dst = unit matrix */
static inline void libvu0_unit_matrix(void *dst)
{
#if VU0_ASM
    __asm__ volatile("vsub.xyzw $vf4, $vf0, $vf0\n\tvadd.w $vf4, $vf4, $vf0\n\tvmr32.xyzw $vf5, $vf4\n\t"
                     "vmr32.xyzw $vf6, $vf5\n\tvmr32.xyzw $vf7, $vf6\n\tsqc2 $vf4, 0x30(%0)\n\tsqc2 $vf5, 0x20(%0)\n\t"
                     "sqc2 $vf6, 0x10(%0)\n\tsqc2 $vf7, 0(%0)"
                     : : "r"(dst) : "memory");
#else
    float *m = dst;
    int i;

    for (i = 0; i < 16; i++) {
        m[i] = i % 5 == 0 ? 1.0f : 0.0f;
    }
#endif
}

/* dst = min(max(src, lower), upper) */
static inline void libvu0_clamp(void *dst, const void *src, float lower, float upper)
{
#if VU0_ASM
    __asm__ volatile("mfc1 $8, %0\n\tmfc1 $9, %1\n\tlqc2 $vf6, 0(%2)\n\tqmtc2.ni $8, $vf4\n\tqmtc2.ni $9, $vf5\n\t"
                     "vmaxx.xyzw $vf6, $vf6, $vf4x\n\tvminix.xyzw $vf6, $vf6, $vf5x\n\tsqc2 $vf6, 0(%3)"
                     : : "f"(lower), "f"(upper), "r"(src), "r"(dst) : "$8", "$9", "memory");
#else
    Vu0Vec v = vu0m_load(src);
    int i;

    for (i = 0; i < 4; i++) {
        v.f[i] = v.f[i] > lower ? v.f[i] : lower;
        v.f[i] = v.f[i] < upper ? v.f[i] : upper;
    }
    vu0m_store(dst, v);
#endif
}

#if !VU0_ASM
/* c = m * v, c.xyz / c.w and c.w as integers with 4 fraction bits, or z and w without fraction bits */
static inline void libvu0_m_project(void *dst, const Vu0Vec *m, const void *src, int integerDepth)
{
    Vu0Vec v = vu0m_load(src), whole;

    v = vu0m_xform(m, v.f[0], v.f[1], v.f[2], v.f[3]);
    v = vu0m_scalev(v, vu0m_div(1.0f, v.f[3]), 3);
    whole = vu0m_ftoiv(v, 0, 4);
    v = vu0m_ftoiv(v, 4, 4);
    if (integerDepth) {
        v.i[2] = whole.i[2];
        v.i[3] = whole.i[3];
    }
    vu0m_store(dst, v);
}
#endif

/* INLINE_ASM: projects `count` (> 0) points to screen coordinates. Evidence: trapping addi, loop inside the block */
static inline void libvu0_project_points(void *dst, const void *matrix, const void *src, int count, int integerDepth)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0(%1)\n\tlqc2 $vf5, 0x10(%1)\n\tlqc2 $vf6, 0x20(%1)\n\tlqc2 $vf7, 0x30(%1)\n\t1:\n\t"
                     "lqc2 $vf8, 0(%2)\n\tvmulax.xyzw ACC, $vf4, $vf8x\n\tvmadday.xyzw ACC, $vf5, $vf8y\n\t"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n\tvmaddw.xyzw $vf9, $vf7, $vf8w\n\tvdiv Q, $vf0w, $vf9w\n\t"
                     "vwaitq\n\tvmulq.xyz $vf9, $vf9, Q\n\tvftoi4.xyzw $vf10, $vf9\n\tbeqz %4, 2f\n\t"
                     "vftoi0.zw $vf10, $vf9\n\t2:\n\tsqc2 $vf10, 0(%0)\n\taddi %3, %3, -1\n\taddi %2, %2, 16\n\t"
                     "addi %0, %0, 16\n\tbne $0, %3, 1b"
                     : "+r"(dst), "+r"(matrix), "+r"(src), "+r"(count) : "r"(integerDepth) : "memory");
#else
    Vu0Vec row[4];

    vu0m_load4(row, matrix);
    do {
        libvu0_m_project(dst, row, src, integerDepth);
        dst = (Vu0Vec *)dst + 1;
        src = (const Vu0Vec *)src + 1;
    } while (--count != 0);
#endif
}

/* projects one point */
static inline void libvu0_project_point(void *dst, const void *matrix, const void *src, int integerDepth)
{
#if VU0_ASM
    __asm__ volatile("lqc2 $vf4, 0x0(%0)\n\tlqc2 $vf5, 0x10(%0)\n\tlqc2 $vf6, 0x20(%0)\n\tlqc2 $vf7, 0x30(%0)\n\t"
                     "lqc2 $vf8, 0x0(%1)\n\tvmulax.xyzw ACC, $vf4, $vf8x\n\tvmadday.xyzw ACC, $vf5, $vf8y\n\t"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n\tvmaddw.xyzw $vf9, $vf7, $vf8w\n\tvdiv Q, $vf0w, $vf9w\n\t"
                     "vwaitq\n\tvmulq.xyz $vf9, $vf9, Q\n\tvftoi4.xyzw $vf10, $vf9"
                     : : "r"(matrix), "r"(src) : "memory");
    if (integerDepth) {
        __asm__ volatile("vftoi0.zw $vf10, $vf9");
    }
    __asm__ volatile("sqc2 $vf10, 0x0(%0)" : : "r"(dst) : "memory");
#else
    Vu0Vec row[4];

    vu0m_load4(row, matrix);
    libvu0_m_project(dst, row, src, integerDepth);
#endif
}

#if !VU0_ASM
/* the sticky zero (0x40) and sign (0x80) flags of a value */
static inline int libvu0_m_sticky(float f)
{
    return f == 0.0f ? 0x40 : f < 0.0f ? 0x80 : 0;
}
/* flags of x, y, w and of 4096 - x, 4096 - y */
static inline int libvu0_m_screen_flags(const void *p)
{
    Vu0Vec v = vu0m_load(p);

    return libvu0_m_sticky(v.f[0]) | libvu0_m_sticky(v.f[1]) | libvu0_m_sticky(v.f[3]) |
           libvu0_m_sticky(4096.0f - v.f[0]) | libvu0_m_sticky(4096.0f - v.f[1]);
}
#endif

/* Screen test: 0 if 0 < x < 4096, 0 < y < 4096 and w > 0, otherwise bit 6 (one of the differences is 0) or bit 7 (negative) */
static inline int libvu0_clip_screen(const void *a)
{
#if VU0_ASM
    int r;
    unsigned long k;

    __asm__ volatile("vsub.xyzw $vf4, $vf0, $vf0");
    k = 0x4580000045800000UL; /* 4096.0f, 4096.0f */
    __asm__ volatile("lqc2 $vf7, 0x0(%0)" : : "r"(a) : "memory");
    __asm__ volatile("qmtc2.ni %0, $vf6" : : "r"(k));
    __asm__ volatile("ctc2.ni $0, $vi16");
    __asm__ volatile("vsub.xyw $vf5, $vf7, $vf4");
    __asm__ volatile("vsub.xy $vf5, $vf6, $vf7");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    VU0_CFC2_NI(r, 16);
    return r & 0xC0;
#else
    return libvu0_m_screen_flags(a);
#endif
}

/* the same for three points together */
static inline int libvu0_clip_screen3(const void *a, const void *b, const void *c)
{
#if VU0_ASM
    int r;
    unsigned long k;

    __asm__ volatile("vsub.xyzw $vf4, $vf0, $vf0");
    k = 0x4580000045800000UL; /* 4096.0f, 4096.0f */
    __asm__ volatile("lqc2 $vf6, 0x0(%0)" : : "r"(a) : "memory");
    __asm__ volatile("lqc2 $vf8, 0x0(%0)" : : "r"(b) : "memory");
    __asm__ volatile("lqc2 $vf9, 0x0(%0)" : : "r"(c) : "memory");
    __asm__ volatile("qmtc2.ni %0, $vf7" : : "r"(k));
    __asm__ volatile("ctc2.ni $0, $vi16");
    __asm__ volatile("vsub.xyw $vf5, $vf6, $vf4");
    __asm__ volatile("vsub.xy $vf5, $vf7, $vf6");
    __asm__ volatile("vsub.xyw $vf5, $vf8, $vf4");
    __asm__ volatile("vsub.xy $vf5, $vf7, $vf8");
    __asm__ volatile("vsub.xyw $vf5, $vf9, $vf4");
    __asm__ volatile("vsub.xy $vf5, $vf7, $vf9");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    VU0_CFC2_NI(r, 16);
    return r & 0xC0;
#else
    return libvu0_m_screen_flags(a) | libvu0_m_screen_flags(b) | libvu0_m_screen_flags(c);
#endif
}

/* INLINE_ASM: LIBVU0_ALL_OUTSIDE(flags, lower, upper, matrix, vertices, count): flags = 1 if all `count` (> 0) points are
 * outside of the clip box, 0 as soon as one is inside: with c = m * v that is
 * lower.x * c.w < c.x < upper.x * c.w, the same for y, and lower.w < c.w < upper.w. The asm also reads the vector after the
 * last one. Evidence: vnop padding for the flag pipeline, trapping addi.
 * A macro, because the compiler runs out of registers for it in an inline function. */
#if VU0_ASM
#define LIBVU0_ALL_OUTSIDE(flags, lower, upper, matrix, vertices, count) \
    __asm__ volatile( \
        "lqc2 $vf8, 0(%1)\n\tlqc2 $vf4, 0(%3)\n\tlqc2 $vf5, 0x10(%3)\n\tlqc2 $vf6, 0x20(%3)\n\t" \
        "lqc2 $vf7, 0x30(%3)\n\tlqc2 $vf9, 0(%4)\n\tlqc2 $vf10, 0(%5)\n\tlqc2 $vf11, 0(%4)\n\t" \
        "lqc2 $vf12, 0(%5)\n\t1:\n\tvmulax.xyzw ACC, $vf4, $vf8x\n\tvmadday.xyzw ACC, $vf5, $vf8y\n\t" \
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n\tvmaddw.xyzw $vf8, $vf7, $vf8w\n\tvmulw.xyz $vf11, $vf9, $vf8w\n\t" \
        "vmulw.xyz $vf12, $vf10, $vf8w\n\tvnop\n\tvnop\n\tctc2.ni $0, $vi16\n\t" \
        "vsub.xyw $vf11, $vf8, $vf11\n\tvsub.xyw $vf12, $vf12, $vf8\n\tvmove.w $vf11, $vf9\n\t" \
        "vmove.w $vf12, $vf10\n\tvnop\n\taddi %1, %1, 16\n\tlqc2 $vf8, 0(%1)\n\taddi %2, %2, -1\n\t" \
        "cfc2.ni %0, $vi16\n\tandi %0, %0, 0xc0\n\tbeqz %0, 2f\n\tbne $0, %2, 1b\n\taddi %0, $0, 1\n\t2:" \
        : "=&r"(flags), "+r"(vertices), "+r"(count) : "r"(matrix), "r"(lower), "r"(upper) : "memory")
#else
static inline int libvu0_m_all_outside(const void *lower, const void *upper, const void *matrix, const void *vertices, int count)
{
    Vu0Vec lo = vu0m_load(lower), hi = vu0m_load(upper), row[4];

    vu0m_load4(row, matrix);
    do {
        Vu0Vec v = vu0m_load(vertices), c = vu0m_xform(row, v.f[0], v.f[1], v.f[2], v.f[3]);
        float w = c.f[3];

        if (c.f[0] > lo.f[0] * w && c.f[1] > lo.f[1] * w && w > lo.f[3] &&
            c.f[0] < hi.f[0] * w && c.f[1] < hi.f[1] * w && w < hi.f[3]) {
            return 0;
        }
        vertices = (const Vu0Vec *)vertices + 1;
    } while (--count != 0);
    return 1;
}
#define LIBVU0_ALL_OUTSIDE(flags, lower, upper, matrix, vertices, count) \
    ((flags) = libvu0_m_all_outside(lower, upper, matrix, vertices, count))
#endif

#endif /* FFX_VU0_LIB_H */
