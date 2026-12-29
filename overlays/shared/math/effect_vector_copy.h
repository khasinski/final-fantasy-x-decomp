#ifndef FFX_EFFECT_VECTOR_COPY_H
#define FFX_EFFECT_VECTOR_COPY_H

#include "common.h"

static __inline__ void copyEffectVector(u_long128 *dst, const u_long128 *src)
{
    /* DEBT(REG): The SDK-style aligned copy uses a3 for both lq and sq. */
    register u_long128 value __asm__("$7") = *src;
    *dst = value;
}

#endif
