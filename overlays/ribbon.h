#ifndef FFX_OVERLAY_RIBBON_H
#define FFX_OVERLAY_RIBBON_H

#include "common.h"

typedef union {
    u_long128 quad;
    float f[4];
    int i[4];
    unsigned long long halves[2];
} RibbonVector;

typedef struct {
    RibbonVector left[9], right[9];
    u8 colors[2][4];
    int next, count;
} Ribbon;

#endif
