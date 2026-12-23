#ifndef KE_VECTOR_H
#define KE_VECTOR_H

#include "vu0.h"

/* Vector helpers of the trail and tail drawers. They are functions, not macros: the bytes show that every address is
 * computed as an argument, before the VU0 code. VU0_KE_SCALE_XYZ stays a macro in these drawers. */

static inline void keVecCopy(void *dst, const void *src)
{
    VU0_KE_COPY_XYZW(dst, src);
}

static inline void keVecAdd(void *dst, const void *a, const void *b)
{
    VU0_KE_ADD_XYZW(dst, a, b);
}

static inline void keVecSub(void *dst, const void *a, const void *b)
{
    VU0_KE_SUB_XYZW(dst, a, b);
}

static inline void keVecScale(void *dst, const void *src, float f)
{
    VU0_KE_SCALE_XYZW(dst, src, f);
}

/* dst = m * v */
static inline void keVecApplyMatrix(void *dst, const void *m, const void *v)
{
    VU0_KE_APPLY_MATRIX(dst, m, v);
}

/* Truncates x, y, z, w to integers and stores the low byte of each. */
static inline void keVecToBytes(u8 *dst, const void *src)
{
    VU0_KE_FTOI0_SB4(dst, src);
}

#endif
