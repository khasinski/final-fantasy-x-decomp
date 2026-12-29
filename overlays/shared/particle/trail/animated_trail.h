#ifndef FFX_ANIMATED_TRAIL_H
#define FFX_ANIMATED_TRAIL_H

#include "shared/motion/effect_motion_types.h"

typedef struct {
    ShapePlayer animation;
    EffectVec position[32];  /* 0x010: most recent sample is at head */
    ShapeColor startColor, endColor;
    float startScale, endScale;
    float spacing;
    int head;
    int steps;           /* 0x228: maximum number of primitives to draw */
} AnimatedTrail;

#endif
