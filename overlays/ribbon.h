#ifndef FFX_OVERLAY_RIBBON_H
#define FFX_OVERLAY_RIBBON_H

#include "common.h"

typedef union {
    u_long128 quad;
    float f[4];
    int i[4];
    unsigned long long halves[2];
} RibbonVector;

typedef union {
    u32 packed;
    u8 channel[4];
} RibbonColor;

typedef struct {
    RibbonVector left[9], right[9];
    RibbonColor colors[2];
    int next, count;
} Ribbon;

typedef struct {
    Ribbon ribbon;
    s32 fadeDelay;
} DelayedRibbon;

#endif
