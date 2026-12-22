#ifndef FFX_COLOR_TRANSITION_H
#define FFX_COLOR_TRANSITION_H

#include "p6_node.h"

typedef struct {
    float r, g, b, a;
} EffectColor;

/* Initialization computes target - current. The updater adds delta * step to
 * current and packs the four channels into a single RGBA word. */
typedef struct {
    EgoNode node;
    u8 pad1C[4];
    EffectColor current;
    EffectColor target;
    EffectColor delta;
    float phase;
    float step;
    s32 remaining;
    u16 flags;
    u8 drawMode;
    u8 pad5F;
} ColorTransition;

typedef struct {
    ColorTransition *transition;
    struct EgoNode *parent;
} ColorTransitionInit;

typedef struct {
    ColorTransition *transition;
    float step;
    s32 repetitions;
} ColorTransitionMessage;

static inline void initWhiteFade(ColorTransition *color)
{
    color->current.b = 255.0f;
    color->target.a = 128.0f;
    color->current.g = 255.0f;
    color->current.r = 255.0f;
    color->current.a = 0.0f;
    color->target.b = 255.0f;
    color->target.g = 255.0f;
    color->target.r = 255.0f;
}

static inline void initWhiteFadeOut(ColorTransition *color)
{
    color->current.b = 255.0f;
    color->current.a = 128.0f;
    color->current.g = 255.0f;
    color->current.r = 255.0f;
    color->target.b = 255.0f;
    color->target.g = 255.0f;
    color->target.r = 255.0f;
    color->target.a = 0.0f;
}

/* Preserve the store order shared by the scene controllers' white fades. */
static inline void orderWhiteFade(ColorTransitionMessage *message, ColorTransition *color, float *alpha)
{
    /* DEBT(FAKE): The dummy pointer output orders target red before the real pointer store. */
    __asm__("" : "+m"(color->target.r), "=m"(message->transition));
    /* DEBT(FAKE): Repeat the dummy output to order alpha after red and before the pointer. */
    __asm__("" : "+m"(*alpha), "=m"(message->transition));
}

#endif
