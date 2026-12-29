#ifndef OVERLAYS_TYPES_VEC4Q_H
#define OVERLAYS_TYPES_VEC4Q_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef union {
    u_long128 q;
    float f[4];
} Vec4Q;

#endif
