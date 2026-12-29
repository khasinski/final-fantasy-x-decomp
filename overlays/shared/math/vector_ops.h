#ifndef OVL_VECTOR_OPS_H
#define OVL_VECTOR_OPS_H

#include "shared/draw/vu0_overlay.h"

/* 128-bit quadword copy via $a3 ($7), retaining both address operands for ee-gcc scheduling. */
static __inline__ void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

/* 128-bit quadword copy via $a3 ($7) without tying dst to the load operand. */
static __inline__ void copy_vec4_a3(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

#endif
