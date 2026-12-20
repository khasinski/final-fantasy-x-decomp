#ifndef OVL_VECTOR_OPS_H
#define OVL_VECTOR_OPS_H

#include "vu0.h"

/* Apply a component-wise binary operation to xyz, preserving destination w. */
#define OVL_VEC3_OP(op, dst, left, right) \
    __asm__ volatile( \
        "lqc2 $vf1, 0(%1)\n\t" \
        "lqc2 $vf2, 0(%2)\n\t" \
        "lqc2 $vf3, 0(%0)\n\t" \
        op ".xyz $vf3, $vf1, $vf2\n\t" \
        "sqc2 $vf3, 0(%0)" \
        : : "r"(dst), "r"(left), "r"(right) : "memory")

/* 128-bit quadword copy via $a3 ($7), retaining both address operands for ee-gcc scheduling. */
static __inline__ void copy_vec(void *dst, void *src) {
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

/* 128-bit quadword copy via $a3 ($7) without tying dst to the load operand. */
static __inline__ void copy_vec4_a3(void *dst, void *src) {
    MMI_COPY_LQ_A3_SRC(src);
    MMI_COPY_SQ_A3(dst);
}

#endif
