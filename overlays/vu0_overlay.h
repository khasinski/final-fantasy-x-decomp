#ifndef FFX_VU0_OVERLAY_H
#define FFX_VU0_OVERLAY_H

/* VU0 and MMI operations of the battle overlays that vu0.h has no helper for. Each is one macro, because an inline function
 * changes the code of the units built with -O0. The assembly names the registers of the original blocks; the C version is for
 * every other compiler and is checked against it by tests/test_vu0_helpers.py.
 * Where two helpers do the same, they differ in the order of the operands or in the scratch registers, which decides the
 * register allocation of the PS2 build. _SPLIT: one statement per instruction, which the PS2 compiler may move apart. */

#include "vu0.h"

/* ---- vectors ----
 * dst.w is the w of the first source where only xyz is computed, unless it says "w kept". s is a float or its raw bits.
 *   OVL_SUB_XYZ(dst, a, b)                 dst.xyz = a.xyz - b.xyz
 *   OVL_SUB_XYZ_SRC_FIRST(dst, a, b)       the same
 *   OVL_SUB_XYZ_FROM(v, a)                 v.xyz = a.xyz - v.xyz
 *   OVL_ADD_XYZ_DST_SECOND(dst, a, b)      dst.xyz = a.xyz + b.xyz
 *   OVL_ADD_XYZ_NR(dst, a, b)              the same in $vf31, .set noreorder
 *   OVL_SUB_XYZW(dst, a, b)                dst = a - b
 *   OVL_SUB_XYZW_DST_SECOND(dst, a, b)     the same in $vf31
 *   OVL_VEC3_ADD(dst, a, b)                dst.xyz = a.xyz + b.xyz, w kept
 *   OVL_VEC3_ADD_SRC_FIRST(dst, a, b)      the same
 *   OVL_COPY_XYZ(dst, src)                 dst.xyz = src.xyz, w kept
 *   OVL_SCALE_XYZ_INPLACE(v, s)            v.xyz *= s
 *   OVL_SCALE_XYZW_SRC_FIRST(dst, src, s)  dst = src * s
 *   OVL_VEC4_SCALE(dst, src, s)            the same in $vf31
 *   OVL_SCALE_XYZ_F(dst, src, f, bits)     dst.xyz = src.xyz * f; the bits of the float f are left in the integer bits
 *   OVL_SCALE_XYZ_V1(dst, src, f)          dst.xyz = src.xyz * f, through $v1
 *   OVL_SCALE_XYZ_A3(dst, src, f)          dst.xyz = src.xyz * f, through $a3 and $vf31
 *   OVL_VEC3_SCALE_F(dst, src, f, bits)    as OVL_SCALE_XYZ_F in $vf31
 *   OVL_VEC3_SCALE_INPLACE_F(v, f, bits)   v.xyz *= f; bits as above
 *   OVL_VEC3_SCALE_INPLACE_NR(v, s)        v.xyz *= s in $vf31, .set noreorder
 *   OVL_VEC3_SCALE_L(dst, src, s)          dst.xyz = src.xyz * s; the label behind it keeps the next instruction out of a delay slot
 *   OVL_SCALE_XYZ_VF9(v, f, bits)          v.xyz *= f in $vf9/$vf10; bits as above
 *   OVL_SCALE_ROW(v, s)                    v.xyz *= s in $vf9/$vf10
 *   OVL_DIV_XYZ(dst, src, s)               dst.xyz = src.xyz / s
 *   OVL_DIV_XYZ_INPLACE(v, s)              v.xyz /= s
 *   OVL_DIV_XYZ_F(dst, src, f, bits)       dst.xyz = src.xyz / f; bits as above
 *   OVL_VEC3_SUB(dst, a, b)                dst.xyz = a.xyz - b.xyz, w kept */
#if VU0_ASM
#define OVL_SUB_XYZ(dst, a, b) \
    __asm__ volatile( \
        "lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" \
        : : "r"(dst), "r"(a), "r"(b) : "memory")
#define OVL_SUB_XYZ_SRC_FIRST(dst, a, b) \
    __asm__ volatile( \
        "lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)" \
        : : "r"(a), "r"(b), "r"(dst) : "memory")
#define OVL_SUB_XYZ_FROM(v, a) \
    __asm__ volatile( \
        "lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%1)" \
        : : "r"(a), "r"(v) : "memory")
#define OVL_ADD_XYZ_DST_SECOND(dst, a, b) \
    __asm__ volatile( \
        "lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%2)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%1)" \
        : : "r"(a), "r"(dst), "r"(b) : "memory")
#define OVL_ADD_XYZ_NR(dst, a, b) \
    __asm__ volatile( \
        ".set noreorder\n\tlqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\tvadd.xyz $vf31, $vf31, $vf30\n\t" \
        "sqc2 $vf31, 0(%0)\n\t.set reorder" \
        : : "r"(dst), "r"(a), "r"(b) : "memory")
#define OVL_SUB_XYZW(dst, a, b) \
    __asm__ volatile( \
        "lqc2 $vf1,0(%1)\n\tlqc2 $vf2,0(%2)\n\tvsub.xyzw $vf1,$vf1,$vf2\n\tsqc2 $vf1,0(%0)" \
        : : "r"(dst), "r"(a), "r"(b) : "memory")
#define OVL_SUB_XYZW_DST_SECOND(dst, a, b) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%2)\n\tvsub.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%1)" \
        : : "r"(a), "r"(dst), "r"(b) : "memory")
#define OVL_VEC3_ADD(dst, a, b) \
    __asm__ volatile( \
        "lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tlqc2 $vf3, 0(%0)\n\tvadd.xyz $vf3, $vf1, $vf2\n\t" \
        "sqc2 $vf3, 0(%0)" \
        : : "r"(dst), "r"(a), "r"(b) : "memory")
#define OVL_VEC3_ADD_SRC_FIRST(dst, a, b) \
    __asm__ volatile( \
        "lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tlqc2 $vf3, 0(%2)\n\tvadd.xyz $vf3, $vf1, $vf2\n\t" \
        "sqc2 $vf3, 0(%2)" \
        : : "r"(a), "r"(b), "r"(dst) : "memory")
#define OVL_COPY_XYZ(dst, src) \
    __asm__ volatile( \
        "lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvmove.xyz $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" \
        : : "r"(dst), "r"(src) : "memory")
#define OVL_SCALE_XYZ_INPLACE(v, s) \
    __asm__ volatile( \
        "lqc2 $vf1,0(%0)\n\tqmtc2 %1,$vf2\n\tvmulx.xyz $vf1,$vf1,$vf2x\n\tsqc2 $vf1,0(%0)" \
        : : "r"(v), "r"(s) : "memory")
#define OVL_SCALE_XYZW_SRC_FIRST(dst, src, s) \
    __asm__ volatile( \
        "lqc2 $vf1,0(%0)\n\tqmtc2 %2,$vf2\n\tvmulx.xyzw $vf1,$vf1,$vf2x\n\tsqc2 $vf1,0(%1)" \
        : : "r"(src), "r"(dst), "r"(s) : "memory")
#define OVL_VEC4_SCALE(dst, src, s) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%1)\n\tqmtc2.ni %2, $vf30\n\tvmulx.xyzw $vf31, $vf31, $vf30x\n\tsqc2 $vf31, 0(%0)" \
        : : "r"(dst), "r"(src), "r"(s) : "memory")
#define OVL_SCALE_XYZ_F(dst, src, f, bits) \
    __asm__ volatile( \
        "mfc1 %0, %1\n\tlqc2 $vf1, 0(%2)\n\tqmtc2 %0, $vf2\n\tvmulx.xyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%3)" \
        : "=&r"(bits) : "f"(f), "r"(src), "r"(dst) : "memory")
#define OVL_SCALE_XYZ_V1(dst, src, f) \
    __asm__ volatile( \
        "mfc1 $3, %2\n\tlqc2 $vf1, 0(%0)\n\tqmtc2 $3, $vf2\n\tvmulx.xyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%1)" \
        : : "r"(src), "r"(dst), "f"(f) : "$3", "memory")
#define OVL_SCALE_XYZ_A3(dst, src, f) \
    __asm__ volatile( \
        "mfc1 $7, %2\n\tlqc2 $vf31, 0(%0)\n\tqmtc2 $7, $vf30\n\tvmulx.xyz $vf31, $vf31, $vf30x\n\t" \
        "sqc2 $vf31, 0(%1)" \
        : : "r"(src), "r"(dst), "f"(f) : "$7", "memory")
#define OVL_VEC3_SCALE_F(dst, src, f, bits) \
    __asm__ volatile( \
        "mfc1 %0, %3\n\tlqc2 $vf31, 0(%2)\n\tqmtc2 %0, $vf30\n\tvmulx.xyz $vf31, $vf31, $vf30x\n\t" \
        "sqc2 $vf31, 0(%1)" \
        : "=&r"(bits) : "r"(dst), "r"(src), "f"(f) : "memory")
#define OVL_VEC3_SCALE_INPLACE_F(v, f, bits) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%1)\n\tlqc2 $vf29, 0(%1)\n\tmfc1 %0, %2\n\tqmtc2 %0, $vf30\n\t" \
        "vmulx.xyz $vf29xyz, $vf31xyz, $vf30x\n\tsqc2 $vf29, 0(%1)" \
        : "=&r"(bits) : "r"(v), "f"(f) : "memory")
#define OVL_VEC3_SCALE_INPLACE_NR(v, s) \
    __asm__ volatile( \
        ".set push\n\t.set noreorder\n\tlqc2 $vf31, 0(%0)\n\tqmtc2.ni %1, $vf30\n\t" \
        "vmulx.xyz $vf31, $vf31, $vf30x\n\tsqc2 $vf31, 0(%0)\n\t.set pop" \
        : : "r"(v), "r"(s) : "memory")
#define OVL_VEC3_SCALE_L(dst, src, s) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%1)\n\tqmtc2.ni %2, $vf30\n\tvmulx.xyz $vf31, $vf31, $vf30x\n\tsqc2 $vf31, 0(%0)\n\t1:" \
        : : "r"(dst), "r"(src), "r"(s) : "memory")
#define OVL_SCALE_XYZ_VF9(v, f, bits) \
    __asm__ volatile( \
        "mfc1 %0, %2\n\tqmtc2 %0, $vf9\n\tlqc2 $vf10, 0(%1)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%1)" \
        : "=&r"(bits) : "r"(v), "f"(f) : "memory")
#define OVL_SCALE_ROW(v, s) \
    __asm__ volatile( \
        "qmtc2 %1, $vf9\n\tlqc2 $vf10, 0(%0)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%0)" \
        : : "r"(v), "r"(s) : "memory")
#define OVL_DIV_XYZ(dst, src, s) \
    __asm__ volatile( \
        "lqc2 $vf1, 0(%1)\n\tqmtc2 %2, $vf2\n\tvdiv Q,$vf0w,$vf2x\n\tvwaitq\n\tvmulq.xyz $vf1,$vf1,Q\n\t" \
        "sqc2 $vf1, 0(%0)" \
        : : "r"(dst), "r"(src), "r"(s) : "memory")
#define OVL_DIV_XYZ_INPLACE(v, s) \
    __asm__ volatile( \
        "lqc2 $vf1, 0(%0)\n\tqmtc2 %1, $vf2\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\t" \
        "sqc2 $vf1, 0(%0)" \
        : : "r"(v), "r"(s) : "memory")
#define OVL_DIV_XYZ_F(dst, src, f, bits) \
    __asm__ volatile( \
        "mfc1 %0, %1\n\tlqc2 $vf1, 0(%2)\n\tqmtc2.ni %0, $vf2\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\t" \
        "vmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%3)" \
        : "=&r"(bits) : "f"(f), "r"(src), "r"(dst) : "memory")
#define OVL_VEC3_SUB(dst, a, b) \
    __asm__ volatile( \
        "lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tlqc2 $vf3, 0(%0)\n\tvsub.xyz $vf3, $vf1, $vf2\n\tsqc2 $vf3, 0(%0)" \
        : : "r"(dst), "r"(a), "r"(b) : "memory")
#else
#define OVL_SUB_XYZ(dst, a, b) vu0m_sub(dst, a, b, 3)
#define OVL_SUB_XYZ_SRC_FIRST(dst, a, b) vu0m_sub(dst, a, b, 3)
#define OVL_SUB_XYZ_FROM(v, a) vu0m_sub(v, a, v, 3)
#define OVL_ADD_XYZ_DST_SECOND(dst, a, b) vu0m_add(dst, a, b, 3)
#define OVL_ADD_XYZ_NR(dst, a, b) vu0m_add(dst, a, b, 3)
#define OVL_SUB_XYZW(dst, a, b) vu0m_sub(dst, a, b, 4)
#define OVL_SUB_XYZW_DST_SECOND(dst, a, b) vu0m_sub(dst, a, b, 4)
#define OVL_VEC3_ADD(dst, a, b) vu0m_store3(dst, vu0m_addv(vu0m_load(a), vu0m_load(b), 3))
#define OVL_VEC3_ADD_SRC_FIRST(dst, a, b) vu0m_store3(dst, vu0m_addv(vu0m_load(a), vu0m_load(b), 3))
#define OVL_COPY_XYZ(dst, src) vu0m_store3(dst, vu0m_load(src))
#define OVL_SCALE_XYZ_INPLACE(v, s) vu0m_scale(v, v, VU0M_RAW(s), 3)
#define OVL_SCALE_XYZW_SRC_FIRST(dst, src, s) vu0m_scale(dst, src, VU0M_RAW(s), 4)
#define OVL_VEC4_SCALE(dst, src, s) vu0m_scale(dst, src, VU0M_RAW(s), 4)
#define OVL_SCALE_XYZ_F(dst, src, f, bits) (vu0m_scale(dst, src, f, 3), VU0M_SET_RAW(bits, f))
#define OVL_SCALE_XYZ_V1(dst, src, f) vu0m_scale(dst, src, f, 3)
#define OVL_SCALE_XYZ_A3(dst, src, f) vu0m_scale(dst, src, f, 3)
#define OVL_VEC3_SCALE_F(dst, src, f, bits) (vu0m_scale(dst, src, f, 3), VU0M_SET_RAW(bits, f))
#define OVL_VEC3_SCALE_INPLACE_F(v, f, bits) (vu0m_scale(v, v, f, 3), VU0M_SET_RAW(bits, f))
#define OVL_VEC3_SCALE_INPLACE_NR(v, s) vu0m_scale(v, v, VU0M_RAW(s), 3)
#define OVL_VEC3_SCALE_L(dst, src, s) vu0m_scale(dst, src, VU0M_RAW(s), 3)
#define OVL_SCALE_XYZ_VF9(v, f, bits) (vu0m_scale(v, v, f, 3), VU0M_SET_RAW(bits, f))
#define OVL_SCALE_ROW(v, s) vu0m_scale(v, v, VU0M_RAW(s), 3)
#define OVL_DIV_XYZ(dst, src, s) vu0m_scale(dst, src, vu0m_div(1.0f, VU0M_RAW(s)), 3)
#define OVL_DIV_XYZ_INPLACE(v, s) vu0m_scale(v, v, vu0m_div(1.0f, VU0M_RAW(s)), 3)
#define OVL_DIV_XYZ_F(dst, src, f, bits) (vu0m_scale(dst, src, vu0m_div(1.0f, f), 3), VU0M_SET_RAW(bits, f))
#define OVL_VEC3_SUB(dst, a, b) vu0m_store3(dst, vu0m_subv(vu0m_load(a), vu0m_load(b), 3))
#endif

#endif /* FFX_VU0_OVERLAY_H */
