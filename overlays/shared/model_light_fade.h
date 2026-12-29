#ifndef FFX_MODEL_LIGHT_FADE_H
#define FFX_MODEL_LIGHT_FADE_H

#include "common.h"

typedef struct {
    u8 pad00[0x20];
    float currentColor[4];
    float color[4];          /* Target color. */
    float colorDelta[4];
    float currentAmbient[4];
    float factors[4];        /* Target ambient factors. */
    float ambientDelta[4];
    float originalAmbient[4];
    int originalColor[4];
    float rate;
    float progress;
    float endThreshold;
    float darkThreshold;
    u32 flags;
} ModelLight;

typedef struct {
    ModelLight *object;
    struct EgoNode *parent;
} ModelLightInit;

typedef struct {
    ModelLight *object;
    s32 mode;
    float rate;
} LightFadeSetup;

typedef struct {
    LightFadeSetup fade;
    float endThreshold;
} LightFadeWithThreshold;

#endif
