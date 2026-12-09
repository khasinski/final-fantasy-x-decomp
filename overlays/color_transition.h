#ifndef FFX_COLOR_TRANSITION_H
#define FFX_COLOR_TRANSITION_H

#include "common.h"

typedef struct {
    float r, g, b, a;
} EffectColor;

/* Initialization computes target - current. The updater adds delta * step to
 * current and packs the four channels into a single RGBA word. */
typedef struct {
    u8 pad00[0x20];
    EffectColor current;
    EffectColor target;
    EffectColor delta;
    float phase;
    float step;
    s32 remaining;
    u16 flags;
} ColorTransition;

typedef struct {
    ColorTransition *transition;
    struct P6Node *parent;
} ColorTransitionInit;

typedef struct {
    ColorTransition *transition;
    float step;
    s32 repetitions;
} ColorTransitionMessage;

#endif
