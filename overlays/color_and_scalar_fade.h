#ifndef FFX_COLOR_AND_SCALAR_FADE_H
#define FFX_COLOR_AND_SCALAR_FADE_H

#include "common.h"

typedef struct {
    void *object;
    s32 mode;
    float colorRate;
    float scalarRate;
} ColorAndScalarFade;

#endif
