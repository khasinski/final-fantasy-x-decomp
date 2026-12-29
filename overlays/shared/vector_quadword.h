#ifndef OVERLAYS_TYPES_VEC128_H
#define OVERLAYS_TYPES_VEC128_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef union {
    float v[4];
    u_long128 q;
} Vec128;

#endif
