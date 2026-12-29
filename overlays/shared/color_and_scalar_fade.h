#ifndef FFX_COLOR_AND_SCALAR_FADE_H
#define FFX_COLOR_AND_SCALAR_FADE_H

#include "common.h"

/* The blur renderer uses the scalar as its zoom factor. Fixed-rate mode
 * advances stored deltas and phases. Mode bit 1 instead approaches each
 * target by a fraction of the remaining difference on every update. */
typedef struct {
    float currentColor[4];
    float targetColor[4];
    float colorDelta[4];
    float colorRate;
    float colorPhase;
    float scalarRate;
    float scalarPhase;
    float currentScalar;
    float targetScalar;
    float scalarDelta;
    u32 flags;
} ColorAndScalarChannels;

typedef struct {
    u8 pad00[0x20];
    ColorAndScalarChannels channels;
} ColorAndScalarTarget;

typedef struct {
    void *object;
    s32 mode;
    float colorRate;
    float scalarRate;
} ColorAndScalarFade;

#endif
