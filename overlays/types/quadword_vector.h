#ifndef OVERLAYS_TYPES_QVEC_H
#define OVERLAYS_TYPES_QVEC_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef union {
    float f[4];
    u_long128 q;
} QVec;

#endif
