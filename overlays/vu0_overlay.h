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

/* ---- vectors in single statements ----
 * As above, for places where the instructions of one operation are separate statements. OVL_ADD_XYZ_SPLIT names a, b and dst in turn;
 * _IN2 and _IN3 name more pointers in the first statement, which makes the PS2 compiler prepare them earlier.
 *   OVL_ADD_XYZ_SPLIT(dst, a, b)            dst.xyz = a.xyz + b.xyz
 *   OVL_SUB_XYZ_SPLIT(dst, a, b)            dst.xyz = a.xyz - b.xyz
 *   OVL_ADD_XYZ_SPLIT_IN2(dst, a, b)        dst.xyz = a.xyz + b.xyz
 *   OVL_ADD_XYZ_SPLIT_PAIR(dst, a, b)       the same, both loads in one statement
 *   OVL_ADD_XYZ_SPLIT_LOAD(dst, a, b)       the same, only the first load on its own
 *   OVL_DIV_XYZ_SPLIT(dst, src, s)          dst.xyz = src.xyz / s
 *   OVL_VEC3_ADD_SPLIT(dst, a, b)           dst.xyz = a.xyz + b.xyz, w kept
 *   OVL_VEC3_ADD_SPLIT_IN3(dst, a, b)       the same
 *   OVL_VEC3_SCALE_BY_X_SPLIT(dst, src, s)  dst.xyz = src.xyz * s->x
 *   OVL_VEC3_SCALE_SPLIT(dst, src, s)       dst.xyz = src.xyz * s, w kept
 *   OVL_VEC3_SCALE_SPLIT_PAIR(dst, src, s)  the same in two statements
 *   OVL_SCALE_FTOI0_VF31X_SPLIT(dst, src)   dst = (int)(src * $vf31.x); set the factor with VU0_QMTC2(31, s) */
#if VU0_ASM
#define OVL_ADD_XYZ_SPLIT(dst, a, b) \
    __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(a) : "memory"); \
    __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(b) : "memory"); \
    __asm__ volatile("vadd.xyz $vf1, $vf1, $vf2"); \
    __asm__ volatile("sqc2 $vf1, 0(%0)" : : "r"(dst) : "memory")
#define OVL_SUB_XYZ_SPLIT(dst, a, b) \
    __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(a) : "memory"); \
    __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(b) : "memory"); \
    __asm__ volatile("vsub.xyz $vf1, $vf1, $vf2"); \
    __asm__ volatile("sqc2 $vf1, 0(%0)" : : "r"(dst) : "memory")
#define OVL_ADD_XYZ_SPLIT_IN2(dst, a, b) \
    __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(a), "r"(b) : "memory"); \
    __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(b) : "memory"); \
    __asm__ volatile("vadd.xyz $vf1, $vf1, $vf2"); \
    __asm__ volatile("sqc2 $vf1, 0(%0)" : : "r"(dst) : "memory")
#define OVL_ADD_XYZ_SPLIT_PAIR(dst, a, b) \
    __asm__ volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)" : : "r"(a), "r"(b) : "memory"); \
    __asm__ volatile("vadd.xyz $vf1, $vf1, $vf2"); \
    __asm__ volatile("sqc2 $vf1, 0(%0)" : : "r"(dst) : "memory")
#define OVL_ADD_XYZ_SPLIT_LOAD(dst, a, b) \
    __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(a), "r"(b) : "memory"); \
    __asm__ volatile( \
        "lqc2 $vf2, 0(%0)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%1)" \
        : : "r"(b), "r"(dst) : "memory")
#define OVL_DIV_XYZ_SPLIT(dst, src, s) \
    __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(src), "r"(s) : "memory"); \
    __asm__ volatile("qmtc2 %0, $vf2" : : "r"(s)); \
    __asm__ volatile("vdiv Q, $vf0w, $vf2x"); \
    __asm__ volatile("vwaitq"); \
    __asm__ volatile("vmulq.xyz $vf1, $vf1, Q"); \
    __asm__ volatile("sqc2 $vf1, 0(%0)" : : "r"(dst) : "memory")
#define OVL_VEC3_ADD_SPLIT(dst, a, b) \
    __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(a) : "memory"); \
    __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(b) : "memory"); \
    __asm__ volatile("lqc2 $vf3, 0(%0)" : : "r"(dst) : "memory"); \
    __asm__ volatile("vadd.xyz $vf3, $vf1, $vf2"); \
    __asm__ volatile("sqc2 $vf3, 0(%0)" : : "r"(dst) : "memory")
#define OVL_VEC3_ADD_SPLIT_IN3(dst, a, b) \
    __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(a), "r"(b), "r"(dst) : "memory"); \
    __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(b) : "memory"); \
    __asm__ volatile("lqc2 $vf3, 0(%0)" : : "r"(dst) : "memory"); \
    __asm__ volatile("vadd.xyz $vf3, $vf1, $vf2"); \
    __asm__ volatile("sqc2 $vf3, 0(%0)" : : "r"(dst) : "memory")
#define OVL_VEC3_SCALE_BY_X_SPLIT(dst, src, s) \
    __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(s) : "memory"); \
    __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(src) : "memory"); \
    __asm__ volatile("vmulx.xyz $vf2, $vf2, $vf1x"); \
    __asm__ volatile("sqc2 $vf2, 0(%0)" : : "r"(dst) : "memory")
#define OVL_VEC3_SCALE_SPLIT(dst, src, s) \
    __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(src) : "memory"); \
    __asm__ volatile("lqc2 $vf29, 0(%0)" : : "r"(dst) : "memory"); \
    __asm__ volatile("qmtc2 %0, $vf30" : : "r"(s)); \
    __asm__ volatile("vmulx.xyz $vf29, $vf31, $vf30x"); \
    __asm__ volatile("sqc2 $vf29, 0(%0)" : : "r"(dst) : "memory")
#define OVL_VEC3_SCALE_SPLIT_PAIR(dst, src, s) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tlqc2 $vf29, 0(%1)" : : "r"(src), "r"(dst) : "memory"); \
    __asm__ volatile( \
        "qmtc2 %0, $vf30\n\tvmulx.xyz $vf29, $vf31, $vf30x\n\tsqc2 $vf29, 0(%1)" \
        : : "r"(s), "r"(dst) : "memory", "$5")
#define OVL_SCALE_FTOI0_VF31X_SPLIT(dst, src) \
    __asm__ volatile("lqc2 $vf30, 0(%0)" : : "r"(src) : "memory"); \
    __asm__ volatile("vmulx.xyzw $vf30, $vf30, $vf31x"); \
    __asm__ volatile("vftoi0.xyzw $vf30, $vf30"); \
    __asm__ volatile("sqc2 $vf30, 0(%0)" : : "r"(dst) : "memory")
#else
#define OVL_ADD_XYZ_SPLIT(dst, a, b) vu0m_add(dst, a, b, 3)
#define OVL_SUB_XYZ_SPLIT(dst, a, b) vu0m_sub(dst, a, b, 3)
#define OVL_ADD_XYZ_SPLIT_IN2(dst, a, b) vu0m_add(dst, a, b, 3)
#define OVL_ADD_XYZ_SPLIT_PAIR(dst, a, b) vu0m_add(dst, a, b, 3)
#define OVL_ADD_XYZ_SPLIT_LOAD(dst, a, b) vu0m_add(dst, a, b, 3)
#define OVL_DIV_XYZ_SPLIT(dst, src, s) vu0m_scale(dst, src, vu0m_div(1.0f, VU0M_RAW(s)), 3)
#define OVL_VEC3_ADD_SPLIT(dst, a, b) vu0m_store3(dst, vu0m_addv(vu0m_load(a), vu0m_load(b), 3))
#define OVL_VEC3_ADD_SPLIT_IN3(dst, a, b) vu0m_store3(dst, vu0m_addv(vu0m_load(a), vu0m_load(b), 3))
#define OVL_VEC3_SCALE_BY_X_SPLIT(dst, src, s) vu0m_scale(dst, src, vu0m_load(s).f[0], 3)
#define OVL_VEC3_SCALE_SPLIT(dst, src, s) vu0m_store3(dst, vu0m_scalev(vu0m_load(src), VU0M_RAW(s), 3))
#define OVL_VEC3_SCALE_SPLIT_PAIR(dst, src, s) vu0m_store3(dst, vu0m_scalev(vu0m_load(src), VU0M_RAW(s), 3))
#define OVL_SCALE_FTOI0_VF31X_SPLIT(dst, src) vu0m_store(dst, vu0m_ftoiv(vu0m_scalev(vu0m_load(src), vu0_regs.vf[31].f[0], 4), 0, 4))
#endif

/* ---- lengths, quotients and random numbers ----
 *   OVL_LENGTH_XYZ_V0(out, v)              out = |v.xyz|, through $v0
 *   OVL_LENGTH_XZ(out, v)                  out = |v.xz|
 *   OVL_SQRT_Y(out, v)                     out = sqrt(v->y)
 *   OVL_SQRT_Y_BEGIN(v)                    Q = sqrt(v->y); OVL_GET_Q(bits) reads Q
 *   OVL_SQRT_MEM(out, x, bits, mem)        out = sqrt(x) and its bits; mem is a variable that has to be stored before
 *   OVL_SQRT_ORDERED(out, x)               out = sqrt(x); the PS2 compiler moves no memory access across it
 *   OVL_NORMALIZE_XYZ(dst, len, src)       dst.xyz = src.xyz / |src.xyz|, and the bits of |src.xyz| in the integer len
 *   OVL_SCALE_XYZ_BITS_FIRST(dst, src, s)  dst.xyz = src.xyz * s
 *   OVL_RANDOM_FLOAT(out)                  out = random number in [0, 1), as VU0_RAND_UNIT
 *   OVL_RANDOM_VELOCITY(out, dir, params)  out.xyz = dir / |dir| * (k.x * r + k.y), out.y -= k.z * r' + k.w; k = params, r and r' random in [0, 1) */
#if VU0_ASM
#define OVL_LENGTH_XYZ_V0(out, v) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%1)\n\tvmul.xyz $vf31, $vf31, $vf31\n\tvaddy.x $vf31, $vf31, $vf31y\n\t" \
        "vaddz.x $vf31, $vf31, $vf31z\n\tvsqrt Q, $vf31x\n\tvwaitq\n\tvaddq.x $vf31, $vf0, Q\n\t" \
        "qmfc2 $2, $vf31\n\tmtc1 $2, %0" \
        : "=f"(out) : "r"(v) : "$2", "memory")
#define OVL_LENGTH_XZ(out, v) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%1)\n\tvmul.xz $vf31, $vf31, $vf31\n\tvaddz.x $vf31, $vf31, $vf31\n\tvsqrt Q, $vf31x\n\t" \
        "vwaitq\n\tvaddq.x $vf31, $vf0, Q\n\tqmfc2 $2, $vf31\n\tmtc1 $2, %0" \
        : "=f"(out) : "r"(v) : "$2", "memory")
#define OVL_SQRT_Y(out, v) \
    __asm__ volatile( \
        "lqc2 $vf10, 0(%1)\n\tvsqrt Q, $vf10y\n\tvwaitq\n\tcfc2 $2, $vi22\n\tmtc1 $2, %0" \
        : "=f"(out) : "r"(v) : "$2")
#define OVL_SQRT_Y_BEGIN(v) \
    __asm__ volatile("lqc2 $vf10, 0(%0)\n\tvsqrt Q, $vf10y\n\tvwaitq" : : "r"(v) : "memory")
#define OVL_GET_Q(bits) \
    __asm__ volatile("cfc2 %0, $vi22" : "=r"(bits))
#define OVL_SQRT_MEM(out, x, bits, mem) \
    __asm__ volatile( \
        "mfc1 %1, %2\n\tqmtc2 %1, $vf2\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tvaddq.x $vf2, $vf0, Q\n\t" \
        "qmfc2 %1, $vf2\n\tmtc1 %1, %0" \
        : "=f"(out), "=&r"(bits) : "f"(x), "m"(mem))
#define OVL_SQRT_ORDERED(out, x) \
    __asm__ volatile( \
        "qmtc2.ni %1, $vf2\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tvaddq.x $vf2, $vf0, Q\n\tqmfc2.ni %0, $vf2" \
        : "=r"(out) : "r"(x) : "memory")
#define OVL_NORMALIZE_XYZ(dst, len, src) \
    __asm__ volatile( \
        "lqc2 $vf10, 0(%1)\n\tvadd.xyz $vf8, $vf0, $vf10\n\tvmul.xyz $vf10, $vf10, $vf10\n\t" \
        "vmove.xyz $vf9, $vf10\n\tvaddx.y $vf9, $vf9, $vf9x\n\tvaddy.z $vf9, $vf9, $vf9y\n\tvsqrt Q, $vf9z\n\t" \
        "vwaitq\n\tvaddq.x $vf10, $vf0, Q\n\tqmfc2 %0, $vf10\n\tvdiv Q, $vf0w, $vf10x\n\tvwaitq\n\t" \
        "vmulq.xyz $vf9, $vf8, Q\n\tsqc2 $vf9, 0(%2)" \
        : "=&r"(len) : "r"(src), "r"(dst) : "memory")
#define OVL_SCALE_XYZ_BITS_FIRST(dst, src, s) \
    __asm__ volatile( \
        "qmtc2 %0, $vf9\n\tlqc2 $vf10, 0(%1)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%2)" \
        : : "r"(s), "r"(src), "r"(dst) : "memory")
#define OVL_RANDOM_FLOAT(out) \
    __asm__ volatile( \
        "addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvitof0.x $vf2, $vf2\n\tvrnext.x $vf1, R\n\t" \
        "vadd.x $vf1, $vf1, $vf2\n\tqmfc2 $2, $vf1\n\tmtc1 $2, %0" \
        : "=f"(out) :  : "$2", "$8")
#define OVL_RANDOM_VELOCITY(out, dir, params) \
    __asm__ volatile( \
        "lqc2 $vf30, 0(%1)\n\tvmul.xyz $vf31, $vf30, $vf30\n\tvaddz.x $vf31, $vf31, $vf31z\n\t" \
        "vaddy.x $vf31, $vf31, $vf31y\n\tvsqrt Q, $vf31x\n\tlqc2 $vf29, 0(%2)\n\tvrnext.x $vf28, R\n\t" \
        "vsubw.x $vf28, $vf28, $vf0w\n\tvmulx.z $vf29, $vf29, $vf28x\n\tvaddz.w $vf29, $vf29, $vf29z\n\t" \
        "vwaitq\n\tvaddq.x $vf31, $vf0, Q\n\tvdiv Q, $vf0w, $vf31x\n\tvrnext.x $vf28, R\n\t" \
        "vsubw.x $vf28, $vf28, $vf0w\n\tvmulx.x $vf29, $vf29, $vf28x\n\tvaddy.x $vf29, $vf29, $vf29y\n\t" \
        "vwaitq\n\tvmulq.xyz $vf31, $vf30, Q\n\tvmulx.xyz $vf31, $vf31, $vf29x\n\t" \
        "vsubw.y $vf31, $vf31, $vf29w\n\tsqc2 $vf31, 0(%0)" \
        : : "r"(out), "r"(dir), "r"(params) : "memory")
#else
static inline float vu0m_len_xz(Vu0Vec v)
{
    return vu0m_sqrt(v.f[0] * v.f[0] + v.f[2] * v.f[2]);
}
static inline void ovl_normalize(void *dst, void *len, const void *src)
{
    Vu0Vec v = vu0m_load(src);
    float n = vu0m_len3v(v);

    __builtin_memcpy(len, &n, 4);
    vu0m_store(dst, vu0m_scalev(v, vu0m_div(1.0f, n), 3));
}
static inline void ovl_random_velocity(void *out, const void *dir, const void *params)
{
    Vu0Vec v = vu0m_normalizev(vu0m_load(dir)), k = vu0m_load(params);
    float drop = k.f[2] * (vu0m_rand_next() - 1.0f) + k.f[3];

    v = vu0m_scalev(v, k.f[0] * (vu0m_rand_next() - 1.0f) + k.f[1], 3);
    v.f[1] -= drop;
    vu0m_store(out, v);
}
#define OVL_LENGTH_XYZ_V0(out, v) ((out) = vu0m_len3(v))
#define OVL_LENGTH_XZ(out, v) ((out) = vu0m_len_xz(vu0m_load(v)))
#define OVL_SQRT_Y(out, v) ((out) = vu0m_sqrt(vu0m_load(v).f[1]))
#define OVL_SQRT_Y_BEGIN(v) (vu0_regs.q = vu0m_sqrt(vu0m_load(v).f[1]))
#define OVL_GET_Q(bits) VU0M_SET_RAW(bits, vu0_regs.q)
#define OVL_SQRT_MEM(out, x, bits, mem) ((out) = vu0m_sqrt(x), VU0M_SET_RAW(bits, out))
#define OVL_SQRT_ORDERED(out, x) VU0M_SET_RAW(out, vu0m_sqrt(VU0M_RAW(x)))
#define OVL_NORMALIZE_XYZ(dst, len, src) ovl_normalize(dst, &(len), src)
#define OVL_SCALE_XYZ_BITS_FIRST(dst, src, s) vu0m_scale(dst, src, VU0M_RAW(s), 3)
#define OVL_RANDOM_FLOAT(out) ((out) = vu0m_rand_unit())
#define OVL_RANDOM_VELOCITY(out, dir, params) ovl_random_velocity(out, dir, params)
#endif

/* ---- transforms ----
 * m is a 4x4 matrix of row vectors, m * v = m[0] * v.x + m[1] * v.y + m[2] * v.z + m[3] * v.w.
 *   OVL_APPLY_MATRIX(dst, m, v)                    dst = m * v
 *   OVL_PROJECT_POINT(dst, m, v)                   dst = m * v, dst.xyz /= dst.w
 *   OVL_SCREEN_OFFSET(dst, m, v, origin)           dst.xy = (m * v).xy / w - origin, origin two 28.4 fixed point words
 *   OVL_SCREEN_OFFSET_SPLIT(dst, m, v, origin)     the same in single statements
 *   OVL_MUL_MATRIX(dst, m, a)                      dst = m * a
 *   OVL_MUL_MATRIX_NR(dst, m, a)                   the same, .set noreorder
 *   OVL_MUL_MATRIX_DST_LAST(dst, m, a)             the same
 *   OVL_ROTATE_XY(m, sc)                           turn the rows x, y of m: x' = x * sc.y + y * sc.x, y' = y * sc.y - x * sc.x (sc = sine, cosine)
 *   OVL_ROTATE_XY_M_FIRST(m, sc)                   the same
 *   OVL_ROTATE_XY_SPLIT(m, sc)                     the same
 *   OVL_LERP_XYZ(dst, a, b, t)                     dst = (a.xyz + (b.xyz - a.xyz) * t, b.w)
 *   OVL_PLANE_POINT(dst, origin, x, y, k)          dst = (origin + x * k.x + y * k.y, 1)
 *   OVL_ORBIT_AXES(end, start, k, x, y, origin)    x = (end - start) * k.x, origin = start + x, y = (0, -1, 0) x x with the length max(k.z - y.x, k.y)
 *   OVL_POINT_AT_DISTANCE(dst, target, origin, k)  dst = (origin + d / |d| * k.w, 1) with d = target - origin; |d| replaces target.x
 *   OVL_TRAIL_SIDE(side, delta, prev, next, bits)  d = next - prev, n = |d.xz|: delta = (d.x / n, n, d.z / n), side = (delta.z, 0, -delta.x) / 2
 *   OVL_CENTER_TRIANGLE(rec, a, b, c)              rec[0] = centre of a, b, c, rec[2..4] = a, b, c - centre, rec[5] = 0
 *   OVL_FTOI4XY_NR(dst, src)                       VU0_ABM_FTOI4XY with .set noreorder
 *   OVL_FTOI4XY(dst, src)                          the same in $vf1/$vf2 */
#if VU0_ASM
#define OVL_APPLY_MATRIX(dst, m, v) \
    __asm__ volatile( \
        "lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0x10(%1)\n\tlqc2 $vf3, 0x20(%1)\n\t" \
        "lqc2 $vf4, 0x30(%1)\n\tvmulax.xyzw ACC,$vf1,$vf5x\n\tvmadday.xyzw ACC,$vf2,$vf5y\n\t" \
        "vmaddaz.xyzw ACC,$vf3,$vf5z\n\tvmaddw.xyzw $vf6,$vf4,$vf5w\n\tsqc2 $vf6, 0(%0)" \
        : : "r"(dst), "r"(m), "r"(v) : "memory")
#define OVL_PROJECT_POINT(dst, m, v) \
    __asm__ volatile( \
        "lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0x10(%1)\n\tlqc2 $vf3, 0x20(%1)\n\t" \
        "lqc2 $vf4, 0x30(%1)\n\tvmulax.xyzw ACC,$vf1,$vf5x\n\tvmadday.xyzw ACC,$vf2,$vf5y\n\t" \
        "vmaddaz.xyzw ACC,$vf3,$vf5z\n\tvmaddw.xyzw $vf6,$vf4,$vf5w\n\tvdiv Q,$vf0w,$vf6w\n\tvwaitq\n\t" \
        "vmulq.xyz $vf6,$vf6,Q\n\tsqc2 $vf6, 0(%0)" \
        : : "r"(dst), "r"(m), "r"(v) : "memory")
#define OVL_SCREEN_OFFSET(dst, m, v, origin) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0x10(%1)\n\tlqc2 $vf3, 0x20(%1)\n\t" \
        "lqc2 $vf4, 0x30(%1)\n\tvmulax.xyzw ACC, $vf1, $vf31x\n\tvmadday.xyzw ACC, $vf2, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf3, $vf31z\n\tvmaddw.xyzw $vf31, $vf4, $vf31w\n\tvdiv Q, $vf0w, $vf31w\n\t" \
        "lqc2 $vf6, 0(%2)\n\tvitof4.xyzw $vf6, $vf6\n\tvwaitq\n\tvmulq.xyz $vf31, $vf31, Q\n\t" \
        "vsub.xy $vf29, $vf31, $vf6\n\tsqc2 $vf29, 0(%3)" \
        : : "r"(v), "r"(m), "r"(origin), "r"(dst) : "memory")
#define OVL_SCREEN_OFFSET_SPLIT(dst, m, v, origin) \
    __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(v) : "memory"); \
    __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(m) : "memory"); \
    __asm__ volatile("lqc2 $vf2, 0x10(%0)" : : "r"(m) : "memory"); \
    __asm__ volatile("lqc2 $vf3, 0x20(%0)" : : "r"(m) : "memory"); \
    __asm__ volatile("lqc2 $vf4, 0x30(%0)" : : "r"(m) : "memory"); \
    __asm__ volatile("vmulax.xyzw ACC, $vf1, $vf31x"); \
    __asm__ volatile("vmadday.xyzw ACC, $vf2, $vf31y"); \
    __asm__ volatile("vmaddaz.xyzw ACC, $vf3, $vf31z"); \
    __asm__ volatile("vmaddw.xyzw $vf31, $vf4, $vf31w"); \
    __asm__ volatile("vdiv Q, $vf0w, $vf31w"); \
    __asm__ volatile("lqc2 $vf6, 0(%0)" : : "r"(origin) : "memory"); \
    __asm__ volatile("vitof4.xyzw $vf6, $vf6"); \
    __asm__ volatile("vwaitq"); \
    __asm__ volatile("vmulq.xyz $vf31, $vf31, Q"); \
    __asm__ volatile("vsub.xy $vf29, $vf31, $vf6"); \
    __asm__ volatile("sqc2 $vf29, 0(%0)" : : "r"(dst) : "memory")
#define OVL_MUL_MATRIX(dst, m, a) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%2)\n\tlqc2 $vf27, 0(%1)\n\tlqc2 $vf28, 0x10(%1)\n\tlqc2 $vf29, 0x20(%1)\n\t" \
        "lqc2 $vf30, 0x30(%1)\n\tvmulax.xyzw ACC, $vf27, $vf31x\n\tvmadday.xyzw ACC, $vf28, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n\tvmaddw.xyzw $vf26, $vf30, $vf31w\n\tlqc2 $vf31, 0x10(%2)\n\t" \
        "sqc2 $vf26, 0(%0)\n\tvmulax.xyzw ACC, $vf27, $vf31x\n\tvmadday.xyzw ACC, $vf28, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n\tvmaddw.xyzw $vf26, $vf30, $vf31w\n\tlqc2 $vf31, 0x20(%2)\n\t" \
        "sqc2 $vf26, 0x10(%0)\n\tvmulax.xyzw ACC, $vf27, $vf31x\n\tvmadday.xyzw ACC, $vf28, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n\tvmaddw.xyzw $vf26, $vf30, $vf31w\n\tlqc2 $vf31, 0x30(%2)\n\t" \
        "sqc2 $vf26, 0x20(%0)\n\tvmulax.xyzw ACC, $vf27, $vf31x\n\tvmadday.xyzw ACC, $vf28, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n\tvmaddw.xyzw $vf26, $vf30, $vf31w\n\tsqc2 $vf26, 0x30(%0)" \
        : : "r"(dst), "r"(m), "r"(a) : "memory")
#define OVL_MUL_MATRIX_NR(dst, m, a) \
    __asm__ volatile( \
        ".set noreorder\n\tlqc2 $vf31, 0(%2)\n\tlqc2 $vf27, 0(%1)\n\tlqc2 $vf28, 16(%1)\n\tlqc2 $vf29, 32(%1)\n\t" \
        "lqc2 $vf30, 48(%1)\n\tvmulax.xyzw ACC, $vf27, $vf31x\n\tvmadday.xyzw ACC, $vf28, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n\tvmaddw.xyzw $vf26, $vf30, $vf31w\n\tlqc2 $vf31, 16(%2)\n\t" \
        "sqc2 $vf26, 0(%0)\n\tvmulax.xyzw ACC, $vf27, $vf31x\n\tvmadday.xyzw ACC, $vf28, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n\tvmaddw.xyzw $vf26, $vf30, $vf31w\n\tlqc2 $vf31, 32(%2)\n\t" \
        "sqc2 $vf26, 16(%0)\n\tvmulax.xyzw ACC, $vf27, $vf31x\n\tvmadday.xyzw ACC, $vf28, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n\tvmaddw.xyzw $vf26, $vf30, $vf31w\n\tlqc2 $vf31, 48(%2)\n\t" \
        "sqc2 $vf26, 32(%0)\n\tvmulax.xyzw ACC, $vf27, $vf31x\n\tvmadday.xyzw ACC, $vf28, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n\tvmaddw.xyzw $vf26, $vf30, $vf31w\n\tsqc2 $vf26, 48(%0)\n\t" \
        ".set reorder" \
        : : "r"(dst), "r"(m), "r"(a) : "memory")
#define OVL_MUL_MATRIX_DST_LAST(dst, m, a) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tlqc2 $vf27, 0(%1)\n\tlqc2 $vf28, 16(%1)\n\tlqc2 $vf29, 32(%1)\n\t" \
        "lqc2 $vf30, 48(%1)\n\tvmulax.xyzw ACC, $vf27, $vf31x\n\tvmadday.xyzw ACC, $vf28, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n\tvmaddw.xyzw $vf26, $vf30, $vf31w\n\tlqc2 $vf31, 16(%0)\n\t" \
        "sqc2 $vf26, 0(%2)\n\tvmulax.xyzw ACC, $vf27, $vf31x\n\tvmadday.xyzw ACC, $vf28, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n\tvmaddw.xyzw $vf26, $vf30, $vf31w\n\tlqc2 $vf31, 32(%0)\n\t" \
        "sqc2 $vf26, 16(%2)\n\tvmulax.xyzw ACC, $vf27, $vf31x\n\tvmadday.xyzw ACC, $vf28, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n\tvmaddw.xyzw $vf26, $vf30, $vf31w\n\tlqc2 $vf31, 48(%0)\n\t" \
        "sqc2 $vf26, 32(%2)\n\tvmulax.xyzw ACC, $vf27, $vf31x\n\tvmadday.xyzw ACC, $vf28, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n\tvmaddw.xyzw $vf26, $vf30, $vf31w\n\tsqc2 $vf26, 48(%2)" \
        : : "r"(a), "r"(m), "r"(dst) : "memory")
#define OVL_ROTATE_XY(m, sc) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tlqc2 $vf29, 0x10(%1)\n\tvmove.xyzw $vf28, $vf30\n\t" \
        "vmulay.xyzw ACC, $vf30, $vf31y\n\tvmaddx.xyzw $vf30, $vf29, $vf31x\n\tsqc2 $vf30, 0(%1)\n\t" \
        "vmulay.xyzw ACC, $vf29, $vf31y\n\tvmsubx.xyzw $vf29, $vf28, $vf31x\n\tsqc2 $vf29, 0x10(%1)" \
        : : "r"(sc), "r"(m) : "memory")
#define OVL_ROTATE_XY_M_FIRST(m, sc) \
    __asm__ volatile( \
        "lqc2 $vf30, 0(%0)\n\tlqc2 $vf29, 16(%0)\n\tlqc2 $vf31, 0(%1)\n\tvmove.xyzw $vf28, $vf30\n\t" \
        "vmulay.xyzw ACC, $vf30, $vf31y\n\tvmaddx.xyzw $vf30, $vf29, $vf31x\n\tvmulay.xyzw ACC, $vf29, $vf31y\n\t" \
        "vmsubx.xyzw $vf29, $vf28, $vf31x\n\tsqc2 $vf30, 0(%0)\n\tsqc2 $vf29, 16(%0)" \
        : : "r"(m), "r"(sc) : "memory")
#define OVL_ROTATE_XY_SPLIT(m, sc) \
    __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(sc) : "memory"); \
    __asm__ volatile("lqc2 $vf30, 0(%0)" : : "r"(m) : "memory"); \
    __asm__ volatile("lqc2 $vf29, 0x10(%0)" : : "r"(m) : "memory"); \
    __asm__ volatile("vmove.xyzw $vf28, $vf30"); \
    __asm__ volatile("vmulay.xyzw ACC, $vf30, $vf31y"); \
    __asm__ volatile("vmaddx.xyzw $vf30, $vf29, $vf31x"); \
    __asm__ volatile("sqc2 $vf30, 0(%0)" : : "r"(m) : "memory"); \
    __asm__ volatile("vmulay.xyzw ACC, $vf29, $vf31y"); \
    __asm__ volatile("vmsubx.xyzw $vf29, $vf28, $vf31x"); \
    __asm__ volatile("sqc2 $vf29, 0x10(%0)" : : "r"(m) : "memory")
#define OVL_LERP_XYZ(dst, a, b, t) \
    __asm__ volatile( \
        "lqc2 $vf9, 0(%1)\n\tlqc2 $vf10, 0(%2)\n\tqmtc2 %3, $vf11\n\tvsub.xyz $vf10, $vf10, $vf9\n\t" \
        "vmulx.xyz $vf10, $vf10, $vf11x\n\tvadd.xyz $vf10, $vf10, $vf9\n\tsqc2 $vf10, 0(%0)" \
        : : "r"(dst), "r"(a), "r"(b), "r"(t) : "memory")
#define OVL_PLANE_POINT(dst, origin, x, y, k) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%2)\n\tlqc2 $vf30, 0(%3)\n\tlqc2 $vf29, 0(%4)\n\tlqc2 $vf28, 0(%1)\n\t" \
        "vmulax.xyz ACC, $vf31, $vf29x\n\tvmadday.xyz ACC, $vf30, $vf29y\n\tvmaddw.xyz $vf31, $vf28, $vf0w\n\t" \
        "vmove.w $vf31, $vf0\n\tsqc2 $vf31, 0(%0)" \
        : : "r"(dst), "r"(origin), "r"(x), "r"(y), "r"(k) : "memory")
#define OVL_ORBIT_AXES(end, start, k, x, y, origin) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tlqc2 $vf29, 0(%2)\n\tvsub.xyz $vf31, $vf31, $vf30\n\t" \
        "vmulx.xyz $vf31, $vf31, $vf29x\n\tsqc2 $vf31, 0(%3)\n\tvadd.xyz $vf28, $vf30, $vf31\n\t" \
        "sqc2 $vf28, 0(%5)\n\tvmove.xz $vf28, $vf0\n\tvsubw.y $vf28, $vf0, $vf0w\n\t" \
        "vopmula.xyz ACC, $vf28, $vf31\n\tvopmsub.xyz $vf28, $vf31, $vf28\n\tvmul.xyz $vf31, $vf28, $vf28\n\t" \
        "vaddy.x $vf31, $vf31, $vf31y\n\tvaddz.x $vf31, $vf31, $vf31z\n\tvsqrt Q, $vf31x\n\tvwaitq\n\t" \
        "vaddq.x $vf31, $vf0, Q\n\tvsubx.z $vf29, $vf29, $vf28x\n\tvmaxy.z $vf29, $vf29, $vf29y\n\t" \
        "vdiv Q, $vf29z, $vf31x\n\tvwaitq\n\tvmulq.xyz $vf28, $vf28, Q\n\tsqc2 $vf28, 0(%4)" \
        : : "r"(end), "r"(start), "r"(k), "r"(x), "r"(y), "r"(origin) : "memory")
#define OVL_POINT_AT_DISTANCE(dst, target, origin, k) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tvsub.xyz $vf27, $vf31, $vf30\n\t" \
        "vmul.xyz $vf28, $vf27, $vf27\n\tvaddy.x $vf28, $vf28, $vf28y\n\tvaddz.x $vf28, $vf28, $vf28z\n\t" \
        "vsqrt Q, $vf28x\n\tvwaitq\n\tvaddq.x $vf28, $vf0, Q\n\tvdiv Q, $vf0w, $vf28x\n\tlqc2 $vf29, 0(%2)\n\t" \
        "vmove.w $vf27, $vf0\n\tsqc2 $vf28, 0(%0)\n\tvwaitq\n\tvmulq.xyz $vf27, $vf27, Q\n\t" \
        "vmulw.xyz $vf27, $vf27, $vf29w\n\tvadd.xyz $vf27, $vf30, $vf27\n\tsqc2 $vf27, 0(%3)" \
        : : "r"(target), "r"(origin), "r"(k), "r"(dst) : "memory")
#define OVL_TRAIL_SIDE(side, delta, prev, next, bits) \
    __asm__ volatile( \
        "lqc2 $vf31,0(%4)\n\tlqc2 $vf30,0(%3)\n\tvsub.xyzw $vf29,$vf31,$vf30\n\tvmul.xz $vf31,$vf29,$vf29\n\t" \
        "vaddz.x $vf30,$vf31,$vf31z\n\tvsqrt Q,$vf30x\n\tvwaitq\n\tvaddq.y $vf30,$vf0,Q\n\t" \
        "vdiv Q,$vf0w,$vf30y\n\tlui %0,0x3f00\n\tqmtc2 %0,$vf31\n\tvsubw.z $vf31,$vf0,$vf0w\n\tvwaitq\n\t" \
        "vmulq.xz $vf30,$vf29,Q\n\tsqc2 $vf30,0(%2)\n\tlqc2 $vf29,0(%2)\n\tvadd.xz $vf30,$vf30,$vf29\n\t" \
        "vmulx.xz $vf30,$vf29,$vf31x\n\tvaddz.x $vf31,$vf0,$vf30z\n\tvmulx.z $vf31,$vf31,$vf30x\n\t" \
        "sqc2 $vf31,0(%1)" \
        : "=&r"(bits) : "r"(side), "r"(delta), "r"(prev), "r"(next) : "memory")
#define OVL_CENTER_TRIANGLE(rec, a, b, c) \
    __asm__ volatile( \
        "lui $2, 0x3eaa\n\tori $2, $2, 0xaaab\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tlqc2 $vf3, 0(%2)\n\t" \
        "vadd.xyzw $vf31, $vf1, $vf2\n\tqmtc2 $2, $vf4\n\tvadd.xyzw $vf31, $vf31, $vf3\n\t" \
        "vmulx.xyz $vf31, $vf31, $vf4x\n\tvsub.xyz $vf1, $vf1, $vf31\n\tvsub.xyz $vf2, $vf2, $vf31\n\t" \
        "vsub.xyz $vf3, $vf3, $vf31\n\tsqc2 $vf31, 0(%3)\n\tsqc2 $vf1, 0x20(%3)\n\tsqc2 $vf2, 0x30(%3)\n\t" \
        "sqc2 $vf3, 0x40(%3)\n\tsq $0, 0x50(%3)" \
        : : "r"(a), "r"(b), "r"(c), "r"(rec) : "$2", "memory")
#define OVL_FTOI4XY_NR(dst, src) \
    __asm__ volatile( \
        ".set noreorder\n\tlqc2 $vf8, 0(%1)\n\tvftoi4.xy $vf7, $vf8\n\tvftoi0.zw $vf7, $vf8\n\t" \
        "sqc2 $vf7, 0(%0)\n\t.set reorder\n\t" \
        : : "r"(dst), "r"(src) : "memory")
#define OVL_FTOI4XY(dst, src) \
    __asm__ volatile( \
        "lqc2 $vf1, 0(%1)\n\tvftoi4.xy $vf2, $vf1\n\tvftoi0.zw $vf2, $vf1\n\tsqc2 $vf2, 0(%0)" \
        : : "r"(dst), "r"(src) : "memory")
#else
static inline Vu0Vec ovl_project(const void *m, const void *v)
{
    Vu0Vec row[4], p = vu0m_load(v);

    vu0m_load4(row, m);
    p = vu0m_xform(row, p.f[0], p.f[1], p.f[2], p.f[3]);
    return vu0m_scalev(p, vu0m_div(1.0f, p.f[3]), 3);
}
static inline void ovl_project_point(void *dst, const void *m, const void *v)
{
    vu0m_store(dst, ovl_project(m, v));
}
static inline void ovl_screen_offset(void *dst, const void *m, const void *v, const void *origin)
{
    vu0m_store(dst, vu0m_subv(ovl_project(m, v), vu0m_itofv(vu0m_load(origin), 4, 4), 2));
}
static inline void ovl_rotate_xy(void *m, const void *sc)
{
    Vu0Vec row[2], old, k = vu0m_load(sc);

    __builtin_memcpy(row, m, sizeof(row));
    old = row[0];
    row[0] = vu0m_addv(vu0m_scalev(old, k.f[1], 4), vu0m_scalev(row[1], k.f[0], 4), 4);
    row[1] = vu0m_subv(vu0m_scalev(row[1], k.f[1], 4), vu0m_scalev(old, k.f[0], 4), 4);
    __builtin_memcpy(m, row, sizeof(row));
}
static inline void ovl_lerp_xyz(void *dst, const void *a, const void *b, float t)
{
    Vu0Vec from = vu0m_load(a);

    vu0m_store(dst, vu0m_addv(vu0m_scalev(vu0m_subv(vu0m_load(b), from, 3), t, 3), from, 3));
}
static inline void ovl_plane_point(void *dst, const void *origin, const void *x, const void *y, const void *k)
{
    Vu0Vec w = vu0m_load(k), p = vu0m_scalev(vu0m_load(x), w.f[0], 3);

    p = vu0m_addv(vu0m_addv(p, vu0m_scalev(vu0m_load(y), w.f[1], 3), 3), vu0m_load(origin), 3);
    p.f[3] = 1.0f;
    vu0m_store(dst, p);
}
static inline void ovl_orbit_axes(const void *end, const void *start, const void *params, void *x, void *y, void *origin)
{
    Vu0Vec a = vu0m_load(start), k = vu0m_load(params), d = vu0m_scalev(vu0m_subv(vu0m_load(end), a, 3), k.f[0], 3);
    Vu0Vec up = vu0m_crossv(vu0m_vec(0.0f, -1.0f, 0.0f, 0.0f), d);
    float n = vu0m_max(k.f[2] - up.f[0], k.f[1]);

    vu0m_store(x, d);
    vu0m_store(origin, vu0m_addv(a, d, 3));
    vu0m_store(y, vu0m_scalev(up, vu0m_div(n, vu0m_len3v(up)), 3));
}
static inline void ovl_point_at_distance(void *dst, void *target, const void *origin, const void *k)
{
    Vu0Vec from = vu0m_load(origin), d = vu0m_subv(vu0m_load(target), from, 3), sq = vu0m_mulv(d, d, 3);
    float n = vu0m_load(k).f[3];

    sq.f[0] = vu0m_len3v(d); /* y and z of target are left as d.y * d.y and d.z * d.z */
    vu0m_store(target, sq);
    d = vu0m_addv(vu0m_scalev(vu0m_scalev(d, vu0m_div(1.0f, sq.f[0]), 3), n, 3), from, 3);
    d.f[3] = 1.0f;
    vu0m_store(dst, d);
}
static inline void ovl_trail_side(void *side, void *delta, const void *prev, const void *next)
{
    Vu0Vec from = vu0m_load(prev), d = vu0m_subv(vu0m_load(next), from, 3);
    float n = vu0m_sqrt(d.f[0] * d.f[0] + d.f[2] * d.f[2]), k = vu0m_div(1.0f, n);

    d = vu0m_vec(vu0m_clamp(d.f[0] * k), n, vu0m_clamp(d.f[2] * k), from.f[3]);
    vu0m_store(delta, d);
    vu0m_store(side, vu0m_vec(d.f[2] * 0.5f, 0.0f, d.f[0] * -0.5f, 0.0f));
}
static inline void ovl_center_triangle(void *rec, const void *a, const void *b, const void *c)
{
    Vu0Vec *r = (Vu0Vec *)rec, p = vu0m_load(a), q = vu0m_load(b), s = vu0m_load(c);

    r[0] = vu0m_scalev(vu0m_addv(vu0m_addv(p, q, 4), s, 4), 0.33333334f, 3);
    r[2] = vu0m_subv(p, r[0], 3);
    r[3] = vu0m_subv(q, r[0], 3);
    r[4] = vu0m_subv(s, r[0], 3);
    vu0m_zero(&r[5], 16);
}
#define OVL_APPLY_MATRIX(dst, m, v) vu0m_apply(dst, m, v)
#define OVL_PROJECT_POINT(dst, m, v) ovl_project_point(dst, m, v)
#define OVL_SCREEN_OFFSET(dst, m, v, origin) ovl_screen_offset(dst, m, v, origin)
#define OVL_SCREEN_OFFSET_SPLIT(dst, m, v, origin) ovl_screen_offset(dst, m, v, origin)
#define OVL_MUL_MATRIX(dst, m, a) vu0m_mul_matrix(dst, m, a)
#define OVL_MUL_MATRIX_NR(dst, m, a) vu0m_mul_matrix(dst, m, a)
#define OVL_MUL_MATRIX_DST_LAST(dst, m, a) vu0m_mul_matrix(dst, m, a)
#define OVL_ROTATE_XY(m, sc) ovl_rotate_xy(m, sc)
#define OVL_ROTATE_XY_M_FIRST(m, sc) ovl_rotate_xy(m, sc)
#define OVL_ROTATE_XY_SPLIT(m, sc) ovl_rotate_xy(m, sc)
#define OVL_LERP_XYZ(dst, a, b, t) ovl_lerp_xyz(dst, a, b, VU0M_RAW(t))
#define OVL_PLANE_POINT(dst, origin, x, y, k) ovl_plane_point(dst, origin, x, y, k)
#define OVL_ORBIT_AXES(end, start, k, x, y, origin) ovl_orbit_axes(end, start, k, x, y, origin)
#define OVL_POINT_AT_DISTANCE(dst, target, origin, k) ovl_point_at_distance(dst, target, origin, k)
#define OVL_TRAIL_SIDE(side, delta, prev, next, bits) (ovl_trail_side(side, delta, prev, next), (bits) = 0x3F000000)
#define OVL_CENTER_TRIANGLE(rec, a, b, c) ovl_center_triangle(rec, a, b, c)
#define OVL_FTOI4XY_NR(dst, src) VU0_ABM_FTOI4XY(dst, src)
#define OVL_FTOI4XY(dst, src) VU0_ABM_FTOI4XY(dst, src)
#endif

/* ---- colours and fades ----
 * k is a vector of rates; (int) cuts every lane.
 *   OVL_APPROACH(v, target, k)                    v += (target - v) * k.x
 *   OVL_APPROACH_FTOI0(v, target, k, out)         the same, out = (int)v
 *   OVL_APPROACH_2(v, target, k, v2, target2)     the same for v2, then k.y += (1 - k.y) * k.x
 *   OVL_APPROACH_2_NR(v, target, k, v2, target2)  the same, .set noreorder
 *   OVL_STEP(v, delta, k)                         v += delta * k.x, k.y += k.x
 *   OVL_STEP_FTOI0(v, delta, k, out)              the same, out = (int)v
 *   OVL_STEP_2(v, delta, k, v2, delta2)           v += delta * k.x, v2 += delta2 * k.x
 *   OVL_STEP_Y_FTOI0(v, delta, k, out)            v += delta * k.y, k.x += k.y, out = (int)v
 *   OVL_COPY_FTOI0(dst, src, out)                 dst = src, out = (int)src
 *   OVL_MUL_FTOI0(dst, a, b)                      dst = (int)(a * b)
 *   OVL_FADE_FTOI12(v, from, to)                  v = to + (from - to) * v.x / v.y as 20.12 fixed point; v holds integers
 *   OVL_FADE_FIX12(v, from, to)                   the same as floats
 *   OVL_COPY_2(dst, src, dst2, src2)              dst = src, dst2 = src2 (both read first)
 *   OVL_SUB_XYZW_2(dst, a, b, dst2, a2, b2)       dst = a - b, dst2 = a2 - b2
 *   OVL_SUB_XYZW_2_NR(dst, a, b, dst2, a2, b2)    the same, the last store under .set noreorder
 *   OVL_STORE_UNIT_W_ONE(u, one, u2)              u = u2 = (0, 0, 0, 1), one = (1, 1, 1, 1)
 *   OVL_STORE_UNIT_W_ONE_SPLIT(u, one, u2)        the same
 *   OVL_FILL_FTOI0(dst, bits)                     all lanes of dst = (int)the float with these bits
 *   OVL_ONE_FTOI0(one, src, out)                  one = (1, 1, 1, 1), out = (int)src
 *   OVL_ONE_FTOI0_OUT_SECOND(one, src, out)       the same
 *   OVL_LIGHT_INIT(src, dst, zero, zero2, one, one2, one3, one4)
 *                                                 dst = (float)src (integers), zero... = 0, one... = 1 in all lanes
 *   OVL_LIGHT_INIT_ONE_FIRST(src, dst, zero, zero2, one, one2, one3, one4)
 *                                                 the same
 *   OVL_CAMERA_TRACK_X(v)                         v[0].xyz = v[1] + (v[0] - v[1]) * v[4].x
 *   OVL_CAMERA_TRACK_Y(v)                         v[2].xyz = v[3] + (v[2] - v[3]) * v[4].y
 *   OVL_CAMERA_SHAKE(v)                           v[12].xyz *= v[13], v[9].xyz = v[10] + v[11] * v[12]
 *   OVL_CAMERA_BACK(v, m)                         v[3] = (v[0].xyz - m * v[8].xyz, v[8].w), m three rows
 *   OVL_CAMERA_RESET(v)                           v[0..4], v[9], v[10], v[12] = (0, 0, 0, 1) */
#if VU0_ASM
#define OVL_APPROACH(v, target, k) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tlqc2 $vf29, 0(%2)\n\tvsub.xyzw $vf30, $vf30, $vf31\n\t" \
        "vmulx.xyzw $vf30, $vf30, $vf29x\n\tvadd.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)" \
        : : "r"(v), "r"(target), "r"(k) : "memory")
#define OVL_APPROACH_FTOI0(v, target, k, out) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tlqc2 $vf29, 0(%2)\n\tvsub.xyzw $vf30, $vf30, $vf31\n\t" \
        "vmulx.xyzw $vf30, $vf30, $vf29x\n\tvadd.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)\n\t" \
        "vftoi0.xyzw $vf31, $vf31\n\tsqc2 $vf31, 0(%3)" \
        : : "r"(v), "r"(target), "r"(k), "r"(out) : "memory")
#define OVL_APPROACH_2(v, target, k, v2, target2) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tlqc2 $vf29, 0(%2)\n\tvsub.xyzw $vf30, $vf30, $vf31\n\t" \
        "vmulx.xyzw $vf30, $vf30, $vf29x\n\tvadd.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)\n\t" \
        "lqc2 $vf31, 0(%3)\n\tlqc2 $vf30, 0(%4)\n\tvsub.xyzw $vf30, $vf30, $vf31\n\t" \
        "vmulx.xyzw $vf30, $vf30, $vf29x\n\tvadd.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%3)\n\t" \
        "vsuby.w $vf31, $vf0, $vf29y\n\tvmulw.x $vf31, $vf29, $vf31w\n\tvaddx.y $vf29, $vf29, $vf31x\n\t" \
        "sqc2 $vf29, 0(%2)\n\tnop" \
        : : "r"(v), "r"(target), "r"(k), "r"(v2), "r"(target2) : "memory")
#define OVL_APPROACH_2_NR(v, target, k, v2, target2) \
    __asm__ volatile( \
        ".set noreorder\n\tlqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tlqc2 $vf29, 0(%2)\n\t" \
        "vsub.xyzw $vf30, $vf30, $vf31\n\tvmulx.xyzw $vf30, $vf30, $vf29\n\tvadd.xyzw $vf31, $vf31, $vf30\n\t" \
        "sqc2 $vf31, 0(%0)\n\tlqc2 $vf31, 0(%3)\n\tlqc2 $vf30, 0(%4)\n\tvsub.xyzw $vf30, $vf30, $vf31\n\t" \
        "vmulx.xyzw $vf30, $vf30, $vf29\n\tvadd.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%3)\n\t" \
        "vsuby.w $vf31, $vf0, $vf29\n\tvmulw.x $vf31, $vf29, $vf31\n\tvaddx.y $vf29, $vf29, $vf31\n\t" \
        "sqc2 $vf29, 0(%2)\n\t.set reorder\n\t" \
        : : "r"(v), "r"(target), "r"(k), "r"(v2), "r"(target2) : "memory")
#define OVL_STEP(v, delta, k) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tlqc2 $vf29, 0(%2)\n\tvmulx.xyzw $vf30, $vf30, $vf29x\n\t" \
        "vadd.xyzw $vf31, $vf31, $vf30\n\tvaddx.y $vf29, $vf29, $vf29x\n\tsqc2 $vf31, 0(%0)\n\tsqc2 $vf29, 0(%2)" \
        : : "r"(v), "r"(delta), "r"(k) : "memory")
#define OVL_STEP_FTOI0(v, delta, k, out) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tlqc2 $vf29, 0(%2)\n\tvmulx.xyzw $vf30, $vf30, $vf29x\n\t" \
        "vadd.xyzw $vf31, $vf31, $vf30\n\tvaddx.y $vf29, $vf29, $vf29x\n\tsqc2 $vf31, 0(%0)\n\t" \
        "sqc2 $vf29, 0(%2)\n\tvftoi0.xyzw $vf31, $vf31\n\tsqc2 $vf31, 0(%3)" \
        : : "r"(v), "r"(delta), "r"(k), "r"(out) : "memory")
#define OVL_STEP_2(v, delta, k, v2, delta2) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tlqc2 $vf29, 0(%2)\n\tvmulx.xyzw $vf30, $vf30, $vf29x\n\t" \
        "vadd.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)\n\tlqc2 $vf31, 0(%3)\n\tlqc2 $vf30, 0(%4)\n\t" \
        "vmulx.xyzw $vf30, $vf30, $vf29x\n\tvadd.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%3)" \
        : : "r"(v), "r"(delta), "r"(k), "r"(v2), "r"(delta2) : "memory")
#define OVL_STEP_Y_FTOI0(v, delta, k, out) \
    __asm__ volatile( \
        "lqc2 $vf30, 0(%0)\n\tlqc2 $vf31, 0(%1)\n\tlqc2 $vf29, 0(%2)\n\tvmuly.xyzw $vf30, $vf30, $vf29y\n\t" \
        "vadd.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%1)\n\tvftoi0.xyzw $vf31, $vf31\n\tsqc2 $vf31, 0(%3)\n\t" \
        "vaddy.x $vf29, $vf29, $vf29y\n\tsqc2 $vf29, 0(%2)" \
        : : "r"(delta), "r"(v), "r"(k), "r"(out) : "memory")
#define OVL_COPY_FTOI0(dst, src, out) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%1)\n\tsqc2 $vf31, 0(%0)\n\tvftoi0.xyzw $vf31, $vf31\n\tsqc2 $vf31, 0(%2)" \
        : : "r"(dst), "r"(src), "r"(out) : "memory")
#define OVL_MUL_FTOI0(dst, a, b) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tvmul.xyzw $vf31, $vf31, $vf30\n\tvftoi0.xyzw $vf31, $vf31\n\t" \
        "sqc2 $vf31, 0(%2)" \
        : : "r"(a), "r"(b), "r"(dst) : "memory")
#define OVL_FADE_FTOI12(v, from, to) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tvitof0.xyzw $vf31xyzw, $vf31xyzw\n\tvdiv Q, $vf31x, $vf31y\n\tlqc2 $vf30, 0(%1)\n\t" \
        "lqc2 $vf29, 0(%2)\n\tvsub.xyzw $vf30xyzw, $vf30xyzw, $vf29xyzw\n\tvwaitq\n\t" \
        "vmulq.xyzw $vf30xyzw, $vf30xyzw, Q\n\tvadd.xyzw $vf29xyzw, $vf29xyzw, $vf30xyzw\n\t" \
        "vftoi12.xyzw $vf29xyzw, $vf29xyzw\n\tsqc2 $vf29, 0(%0)" \
        : : "r"(v), "r"(from), "r"(to) : "memory")
#define OVL_FADE_FIX12(v, from, to) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tvitof0.xyzw $vf31xyzw, $vf31xyzw\n\tvdiv Q, $vf31x, $vf31y\n\tlqc2 $vf30, 0(%1)\n\t" \
        "lqc2 $vf29, 0(%2)\n\tvsub.xyzw $vf30xyzw, $vf30xyzw, $vf29xyzw\n\tvwaitq\n\t" \
        "vmulq.xyzw $vf30xyzw, $vf30xyzw, Q\n\tvadd.xyzw $vf29xyzw, $vf29xyzw, $vf30xyzw\n\t" \
        "vftoi12.xyzw $vf29xyzw, $vf29xyzw\n\tvitof0.xyzw $vf29, $vf29\n\tsqc2 $vf29, 0(%0)" \
        : : "r"(v), "r"(from), "r"(to) : "memory")
#define OVL_COPY_2(dst, src, dst2, src2) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 0(%1)\n\tsqc2 $vf31, 0(%2)\n\tsqc2 $vf30, 0(%3)\n\tnop" \
        : : "r"(src), "r"(src2), "r"(dst), "r"(dst2) : "memory")
#define OVL_SUB_XYZW_2(dst, a, b, dst2, a2, b2) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\tvsub.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)\n\t" \
        "lqc2 $vf31, 0(%4)\n\tlqc2 $vf30, 0(%5)\n\tvsub.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%3)\n\t" \
        : : "r"(dst), "r"(a), "r"(b), "r"(dst2), "r"(a2), "r"(b2) : "memory")
#define OVL_SUB_XYZW_2_NR(dst, a, b, dst2, a2, b2) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\tvsub.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)\n\t" \
        "lqc2 $vf31, 0(%4)\n\tlqc2 $vf30, 0(%5)\n\tvsub.xyzw $vf31, $vf31, $vf30\n\t.set noreorder\n\t" \
        "sqc2 $vf31, 0(%3)\n\t.set reorder" \
        : : "r"(dst), "r"(a), "r"(b), "r"(dst2), "r"(a2), "r"(b2) : "memory")
#define OVL_STORE_UNIT_W_ONE(u, one, u2) \
    __asm__ volatile( \
        "vaddw.xyz $vf31xyz, $vf0xyz, $vf0w\n\tsqc2 $vf0, 0(%0)\n\tsqc2 $vf0, 0(%2)\n\tvmove.w $vf31w, $vf0w\n\t" \
        "sqc2 $vf31, 0(%1)" \
        : : "r"(u), "r"(one), "r"(u2) : "memory")
#define OVL_STORE_UNIT_W_ONE_SPLIT(u, one, u2) \
    __asm__ volatile("vaddw.xyz $vf31xyz, $vf0xyz, $vf0w"); \
    __asm__ volatile("sqc2 $vf0, 0(%0)" : : "r"(u) : "memory"); \
    __asm__ volatile("sqc2 $vf0, 0(%0)" : : "r"(u2) : "memory"); \
    __asm__ volatile("vmove.w $vf31w, $vf0w"); \
    __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(one) : "memory")
#define OVL_FILL_FTOI0(dst, bits) \
    __asm__ volatile( \
        "qmtc2 %1, $vf28\n\tvmr32.xyzw $vf28, $vf28\n\tvaddw.xyz $vf28, $vf0, $vf28w\n\t" \
        "vftoi0.xyzw $vf28, $vf28\n\tsqc2 $vf28, 0(%0)" \
        : : "r"(dst), "r"(bits) : "memory")
#define OVL_ONE_FTOI0(one, src, out) \
    __asm__ volatile( \
        "vaddw.xyz $vf31, $vf0, $vf0w\n\tvmove.w $vf31, $vf0\n\tsqc2 $vf31, 0(%0)\n\tlqc2 $vf31, 0(%1)\n\t" \
        "vftoi0.xyzw $vf31, $vf31\n\tsqc2 $vf31, 0(%2)" \
        : : "r"(one), "r"(src), "r"(out) : "memory")
#define OVL_ONE_FTOI0_OUT_SECOND(one, src, out) \
    __asm__ volatile( \
        "vaddw.xyz $vf31, $vf0, $vf0\n\tvmove.w $vf31, $vf0\n\tsqc2 $vf31, 0(%0)\n\tlqc2 $vf31, 0(%2)\n\t" \
        "vftoi0.xyzw $vf31, $vf31\n\tsqc2 $vf31, 0(%1)\n\t" \
        : : "r"(one), "r"(out), "r"(src) : "memory")
#define OVL_LIGHT_INIT(src, dst, zero, zero2, one, one2, one3, one4) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tvitof0.xyzw $vf30, $vf31\n\tsqc2 $vf30, 0(%1)\n\tvsub.xyzw $vf31, $vf0, $vf0\n\t" \
        "sqc2 $vf31, 0(%2)\n\tsqc2 $vf31, 0(%3)\n\tvaddw.xyz $vf31, $vf0, $vf0w\n\tvmove.w $vf31, $vf0\n\t" \
        "sqc2 $vf31, 0(%4)\n\tsqc2 $vf31, 0(%5)\n\tsqc2 $vf31, 0(%6)\n\tsqc2 $vf31, 0(%7)" \
        : : "r"(src), "r"(dst), "r"(zero), "r"(zero2), "r"(one), "r"(one2), "r"(one3), "r"(one4) : "memory")
#define OVL_LIGHT_INIT_ONE_FIRST(src, dst, zero, zero2, one, one2, one3, one4) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%1)\n\tvitof0.xyzw $vf30, $vf31\n\tsqc2 $vf30, 0(%2)\n\tvsub.xyzw $vf31, $vf0, $vf0\n\t" \
        "sqc2 $vf31, 0(%4)\n\tsqc2 $vf31, 0(%7)\n\tvaddw.xyz $vf31, $vf0, $vf0\n\tvmove.w $vf31, $vf0\n\t" \
        "sqc2 $vf31, 0(%0)\n\tsqc2 $vf31, 0(%3)\n\tsqc2 $vf31, 0(%5)\n\tsqc2 $vf31, 0(%6)\n\t" \
        : : "r"(one), "r"(src), "r"(dst), "r"(one2), "r"(zero), "r"(one3), "r"(one4), "r"(zero2) : "memory")
#define OVL_CAMERA_TRACK_X(v) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 16(%0)\n\tlqc2 $vf29, 64(%0)\n\tvsub.xyz $vf31, $vf31, $vf30\n\t" \
        "vmulx.xyz $vf31, $vf31, $vf29x\n\tvadd.xyz $vf30, $vf30, $vf31\n\tsqc2 $vf30, 0(%0)" \
        : : "r"(v) : "memory")
#define OVL_CAMERA_TRACK_Y(v) \
    __asm__ volatile( \
        "lqc2 $vf31, 32(%0)\n\tlqc2 $vf30, 48(%0)\n\tlqc2 $vf29, 64(%0)\n\tvsub.xyz $vf31, $vf31, $vf30\n\t" \
        "vmuly.xyz $vf31, $vf31, $vf29y\n\tvadd.xyz $vf30, $vf30, $vf31\n\tsqc2 $vf30, 32(%0)" \
        : : "r"(v) : "memory")
#define OVL_CAMERA_SHAKE(v) \
    __asm__ volatile( \
        "lqc2 $vf29, 192(%0)\n\tlqc2 $vf28, 208(%0)\n\tlqc2 $vf31, 160(%0)\n\tlqc2 $vf30, 176(%0)\n\t" \
        "vmul.xyz $vf29, $vf29, $vf28\n\tvmul.xyz $vf28, $vf30, $vf29\n\tvadd.xyz $vf31, $vf31, $vf28\n\t" \
        "sqc2 $vf29, 192(%0)\n\tsqc2 $vf31, 144(%0)" \
        : : "r"(v) : "memory")
#define OVL_CAMERA_BACK(v, m) \
    __asm__ volatile( \
        "lqc2 $vf28, 128(%0)\n\tlqc2 $vf27, 0(%0)\n\tlqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 16(%1)\n\t" \
        "lqc2 $vf29, 32(%1)\n\tvmulax.xyz ACC, $vf31, $vf28x\n\tvmadday.xyz ACC, $vf30, $vf28y\n\t" \
        "vmaddz.xyz $vf28, $vf29, $vf28z\n\tvsub.xyz $vf28, $vf27, $vf28\n\tsqc2 $vf28, 48(%0)" \
        : : "r"(v), "r"(m) : "memory")
#define OVL_CAMERA_RESET(v) \
    __asm__ volatile( \
        "sqc2 $vf0, 0(%0)\n\tsqc2 $vf0, 0x10(%0)\n\tsqc2 $vf0, 0x20(%0)\n\tsqc2 $vf0, 0x30(%0)\n\t" \
        "sqc2 $vf0, 0x40(%0)\n\tsqc2 $vf0, 0x90(%0)\n\tsqc2 $vf0, 0xA0(%0)\n\tsqc2 $vf0, 0xC0(%0)" \
        : : "r"(v) : "memory")
#else
static inline void vu0m_fill(void *d, float f)
{
    vu0m_store(d, vu0m_vec(f, f, f, f));
}
static inline void ovl_approach(void *v, const void *target, float k)
{
    Vu0Vec a = vu0m_load(v);

    vu0m_store(v, vu0m_addv(a, vu0m_scalev(vu0m_subv(vu0m_load(target), a, 4), k, 4), 4));
}
static inline void ovl_approach_2(void *v, const void *target, void *k, void *v2, const void *target2)
{
    float *rate = (float *)k;

    ovl_approach(v, target, rate[0]);
    ovl_approach(v2, target2, rate[0]);
    rate[1] += rate[0] * (1.0f - rate[1]);
}
static inline void ovl_step_2(void *v, const void *delta, const void *k, void *v2, const void *delta2)
{
    float rate = *(const float *)k;

    vu0m_store(v, vu0m_addv(vu0m_load(v), vu0m_scalev(vu0m_load(delta), rate, 4), 4));
    vu0m_store(v2, vu0m_addv(vu0m_load(v2), vu0m_scalev(vu0m_load(delta2), rate, 4), 4));
}
static inline void ovl_step(void *v, const void *delta, void *k)
{
    float *rate = (float *)k;

    vu0m_store(v, vu0m_addv(vu0m_load(v), vu0m_scalev(vu0m_load(delta), rate[0], 4), 4));
    rate[1] += rate[0];
}
static inline void ovl_step_y(void *v, const void *delta, void *k, void *out)
{
    float *rate = (float *)k;

    vu0m_store(v, vu0m_addv(vu0m_load(v), vu0m_scalev(vu0m_load(delta), rate[1], 4), 4));
    vu0m_store_ftoi(out, v, 0);
    rate[0] += rate[1];
}
static inline Vu0Vec ovl_fade(const void *v, const void *from, const void *to)
{
    Vu0Vec n = vu0m_itofv(vu0m_load(v), 0, 4), b = vu0m_load(to);

    return vu0m_addv(b, vu0m_scalev(vu0m_subv(vu0m_load(from), b, 4), vu0m_div(n.f[0], n.f[1]), 4), 4);
}
static inline void ovl_copy_2(void *dst, const void *src, void *dst2, const void *src2)
{
    Vu0Vec a = vu0m_load(src), b = vu0m_load(src2);

    vu0m_store(dst, a);
    vu0m_store(dst2, b);
}
static inline void ovl_fill_ftoi0(void *dst, float f)
{
    vu0m_fill(dst, f);
    vu0m_store_ftoi(dst, dst, 0);
}
static inline void ovl_light_init(const void *src, void *dst, void *zero, void *zero2, void *one, void *one2, void *one3, void *one4)
{
    vu0m_store(dst, vu0m_itofv(vu0m_load(src), 0, 4));
    vu0m_zero(zero, 16);
    vu0m_zero(zero2, 16);
    vu0m_fill(one, 1.0f);
    vu0m_fill(one2, 1.0f);
    vu0m_fill(one3, 1.0f);
    vu0m_fill(one4, 1.0f);
}
/* the camera node: vectors one after another, `lane` is 0 for the first pair and 1 for the second */
static inline void ovl_track(void *v, int lane)
{
    Vu0Vec *n = (Vu0Vec *)v, *a = n + lane * 2;

    *a = vu0m_addv(a[1], vu0m_scalev(vu0m_subv(a[0], a[1], 3), n[4].f[lane], 3), 3);
}
static inline void ovl_shake(void *v)
{
    Vu0Vec *n = (Vu0Vec *)v;

    n[12] = vu0m_mulv(n[12], n[13], 3);
    n[9] = vu0m_addv(n[10], vu0m_mulv(n[11], n[12], 3), 3);
}
static inline void ovl_camera_back(void *v, const void *m)
{
    Vu0Vec *n = (Vu0Vec *)v, row[4];

    __builtin_memcpy(row, m, 48);
    row[3] = row[2];
    row[3] = vu0m_xform(row, n[8].f[0], n[8].f[1], n[8].f[2], 0.0f);
    n[3] = vu0m_subv(n[0], row[3], 3);
    n[3].f[3] = n[8].f[3];
}
static inline void ovl_camera_reset(void *v)
{
    static const u8 index[8] = { 0, 1, 2, 3, 4, 9, 10, 12 };
    int i;

    for (i = 0; i < 8; i++) {
        vu0m_unit_w((Vu0Vec *)v + index[i]);
    }
}
#define OVL_APPROACH(v, target, k) ovl_approach(v, target, ((const float *)(k))[0])
#define OVL_APPROACH_FTOI0(v, target, k, out) (ovl_approach(v, target, ((const float *)(k))[0]), vu0m_store_ftoi(out, v, 0))
#define OVL_APPROACH_2(v, target, k, v2, target2) ovl_approach_2(v, target, k, v2, target2)
#define OVL_APPROACH_2_NR(v, target, k, v2, target2) ovl_approach_2(v, target, k, v2, target2)
#define OVL_STEP(v, delta, k) ovl_step(v, delta, k)
#define OVL_STEP_FTOI0(v, delta, k, out) (ovl_step(v, delta, k), vu0m_store_ftoi(out, v, 0))
#define OVL_STEP_2(v, delta, k, v2, delta2) ovl_step_2(v, delta, k, v2, delta2)
#define OVL_STEP_Y_FTOI0(v, delta, k, out) ovl_step_y(v, delta, k, out)
#define OVL_COPY_FTOI0(dst, src, out) (vu0m_copy(dst, src), vu0m_store_ftoi(out, dst, 0))
#define OVL_MUL_FTOI0(dst, a, b) vu0m_store(dst, vu0m_ftoiv(vu0m_mulv(vu0m_load(a), vu0m_load(b), 4), 0, 4))
#define OVL_FADE_FTOI12(v, from, to) vu0m_store(v, vu0m_ftoiv(ovl_fade(v, from, to), 12, 4))
#define OVL_FADE_FIX12(v, from, to) vu0m_store(v, vu0m_itofv(vu0m_ftoiv(ovl_fade(v, from, to), 12, 4), 0, 4))
#define OVL_COPY_2(dst, src, dst2, src2) ovl_copy_2(dst, src, dst2, src2)
#define OVL_SUB_XYZW_2(dst, a, b, dst2, a2, b2) (vu0m_sub(dst, a, b, 4), vu0m_sub(dst2, a2, b2, 4))
#define OVL_SUB_XYZW_2_NR(dst, a, b, dst2, a2, b2) (vu0m_sub(dst, a, b, 4), vu0m_sub(dst2, a2, b2, 4))
#define OVL_STORE_UNIT_W_ONE(u, one, u2) (vu0m_unit_w(u), vu0m_unit_w(u2), vu0m_fill(one, 1.0f))
#define OVL_STORE_UNIT_W_ONE_SPLIT(u, one, u2) (vu0m_unit_w(u), vu0m_unit_w(u2), vu0m_fill(one, 1.0f))
#define OVL_FILL_FTOI0(dst, bits) ovl_fill_ftoi0(dst, VU0M_RAW(bits))
#define OVL_ONE_FTOI0(one, src, out) (vu0m_fill(one, 1.0f), vu0m_store_ftoi(out, src, 0))
#define OVL_ONE_FTOI0_OUT_SECOND(one, src, out) (vu0m_fill(one, 1.0f), vu0m_store_ftoi(out, src, 0))
#define OVL_LIGHT_INIT(src, dst, zero, zero2, one, one2, one3, one4) ovl_light_init(src, dst, zero, zero2, one, one2, one3, one4)
#define OVL_LIGHT_INIT_ONE_FIRST(src, dst, zero, zero2, one, one2, one3, one4) ovl_light_init(src, dst, zero, zero2, one, one2, one3, one4)
#define OVL_CAMERA_TRACK_X(v) ovl_track(v, 0)
#define OVL_CAMERA_TRACK_Y(v) ovl_track(v, 1)
#define OVL_CAMERA_SHAKE(v) ovl_shake(v)
#define OVL_CAMERA_BACK(v, m) ovl_camera_back(v, m)
#define OVL_CAMERA_RESET(v) ovl_camera_reset(v)
#endif

/* ---- quadword copies and other plain instructions ----
 * The copies go through $a3 like MMI_COPY_VEC_A3. In the split halves the extra operand only keeps its address alive.
 *   OVL_LQ_A3_IN2(dst, src)                 $a3 = src
 *   OVL_SQ_A3_IN2(dst, src)                 dst = $a3
 *   OVL_LQ_A3_M(dst, src)                   $a3 = src, the address folded into the instruction
 *   OVL_SQ_A3_M(dst)                        dst = $a3, the same
 *   OVL_LQ_A3_IN3(dst, src)                 $a3 = src
 *   OVL_SQ_A3_S2(dst)                       dst = $a3, for a dst that the PS2 compiler keeps in $s2
 *   OVL_COPY_VEC_A3_IN3(dst, src, other)    dst = src
 *   OVL_COPY_VEC2_A3(dst, src, dst2, src2)  dst = src, dst2 = src2
 *   OVL_ZERO_128(q)                         q = 0, a 128-bit variable
 *   OVL_MOVE_ZERO(i)                        i = 0 as an instruction of its own
 *   OVL_COPY_ROW(v, off, src)               the vector at the offset off of v = src
 *   OVL_COPY_ROW_2(v, off, off2, src)       the same for two offsets
 *   OVL_LENGTH_XYZ_VF31(out, v)             out = |v.xyz|
 *   OVL_DISTANCE_XYZ_VF31(out, a, b)        out = |a.xyz - b.xyz| */
#if VU0_ASM
#define OVL_LQ_A3_IN2(dst, src) \
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src), "r"(dst) : "$7", "memory")
#define OVL_SQ_A3_IN2(dst, src) \
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst), "r"(src) : "memory")
#define OVL_LQ_A3_M(dst, src) __asm__ volatile("lq $7, %0" : : "m"(*(u_long128 *)(src)), "r"(dst) : "$7", "memory")
#define OVL_SQ_A3_M(dst) __asm__ volatile("sq $7, %0" : "=m"(*(u_long128 *)(dst)) : : "memory")
#define OVL_LQ_A3_IN3(dst, src) \
    __asm__ volatile("lq $7, 0(%1)" : : "r"(dst), "r"(src), "g"(dst) : "$7")
#define OVL_SQ_A3_S2(dst) __asm__ volatile("sq $7, 0($18)" : : : "memory")
#define OVL_COPY_VEC_A3_IN3(dst, src, other) \
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%2)" : : "r"(other), "r"(src), "r"(dst) : "$7", "memory")
#define OVL_COPY_VEC2_A3(dst, src, dst2, src2) \
    __asm__ volatile( \
        "lq $7, 0(%1)\n\tsq $7, 0(%0)\n\tlq $7, 0(%3)\n\tsq $7, 0(%2)" \
        : : "r"(dst), "r"(src), "r"(dst2), "r"(src2) : "$7", "memory")
#define OVL_ZERO_128(q) \
    __asm__("por %0,$0,$0" : "=r"(q))
#define OVL_MOVE_ZERO(i) \
    __asm__("move %0,$0" : "=r"(i))
#define OVL_COPY_ROW(v, off, src) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tsqc2 $vf31, " #off "(%1)" : : "r"(src), "r"(v) : "memory")
#define OVL_COPY_ROW_2(v, off, off2, src) \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tsqc2 $vf31, " #off "(%1)\n\tsqc2 $vf31, " #off2 "(%1)" \
                     : : "r"(src), "r"(v) : "memory")
#define OVL_LENGTH_XYZ_VF31_TAIL \
    "vmul.xyz $vf31, $vf31, $vf31\n\tvaddy.x $vf31, $vf31, $vf31y\n\tvaddz.x $vf31, $vf31, $vf31z\n\tvsqrt Q, $vf31x\n\t" \
    "vwaitq\n\tvaddq.x $vf31, $vf0, Q\n\tqmfc2 $7, $vf31\n\tmtc1 $7, %0"
#define OVL_LENGTH_XYZ_VF31(out, v) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\t" OVL_LENGTH_XYZ_VF31_TAIL : "=f"(out) : "r"(v) : "$7", "memory")
#define OVL_DISTANCE_XYZ_VF31(out, a, b) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\tvsub.xyz $vf31, $vf31, $vf30\n\t" OVL_LENGTH_XYZ_VF31_TAIL \
                     : "=f"(out) : "r"(a), "r"(b) : "$7", "memory")
#else
#define OVL_LQ_A3_IN2(dst, src) MMI_COPY_LQ_A3_SRC(src)
#define OVL_SQ_A3_IN2(dst, src) MMI_COPY_SQ_A3(dst)
#define OVL_LQ_A3_M(dst, src) MMI_COPY_LQ_A3_SRC(src)
#define OVL_SQ_A3_M(dst) MMI_COPY_SQ_A3(dst)
#define OVL_LQ_A3_IN3(dst, src) MMI_COPY_LQ_A3_SRC(src)
#define OVL_SQ_A3_S2(dst) MMI_COPY_SQ_A3(dst)
#define OVL_COPY_VEC_A3_IN3(dst, src, other) vu0m_copy(dst, src)
#define OVL_COPY_VEC2_A3(dst, src, dst2, src2) (vu0m_copy(dst, src), vu0m_copy(dst2, src2))
#define OVL_ZERO_128(q) VU0M_SET_VEC(q, vu0m_vec(0.0f, 0.0f, 0.0f, 0.0f))
#define OVL_MOVE_ZERO(i) ((i) = 0)
#define OVL_COPY_ROW(v, off, src) vu0m_copy((u8 *)(v) + (off), src)
#define OVL_COPY_ROW_2(v, off, off2, src) (vu0m_copy((u8 *)(v) + (off), src), vu0m_copy((u8 *)(v) + (off2), src))
#define OVL_LENGTH_XYZ_VF31(out, v) ((out) = vu0m_len3(v))
#define OVL_DISTANCE_XYZ_VF31(out, a, b) ((out) = vu0m_sqrt(vu0m_dist2(a, b)))
#endif

/* ---- single steps, for places where the operation is spread over other code ---- */
#if VU0_ASM
/* $vf29.xyz = $vf31.xyz * $vf30.x */
#define OVL_SCALE_VF29_BY_VF30X() __asm__ volatile("vmulx.xyz $vf29, $vf31, $vf30x")
#else
#define OVL_SCALE_VF29_BY_VF30X() vu0m_store3(&vu0_regs.vf[29], vu0m_scalev(vu0_regs.vf[31], vu0_regs.vf[30].f[0], 3))
#endif

#endif /* FFX_VU0_OVERLAY_H */
