#ifndef FFX_MODEL_LIGHT_FADE_H
#define FFX_MODEL_LIGHT_FADE_H

#include "common.h"

typedef struct {
    u8 pad00[0x30];
    float color[3];
    u8 pad3C[0x24];
    float factors[4];
    u8 pad70[0x38];
    float alpha;
    u8 padAC[4];
    s32 flags;
} ModelLight;

typedef struct {
    ModelLight *object;
    s32 mode;
    float rate;
} LightFadeSetup;

typedef struct {
    LightFadeSetup fade;
    float alpha;
} LightFadeWithAlpha;

#endif
