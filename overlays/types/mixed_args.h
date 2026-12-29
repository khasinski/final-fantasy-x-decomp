#ifndef OVERLAYS_TYPES_PARAM_H
#define OVERLAYS_TYPES_PARAM_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef union {
    void *p[8];
    float f[8];
    s32 w[8];
} Param;

#endif
