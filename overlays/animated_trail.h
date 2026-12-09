#ifndef FFX_ANIMATED_TRAIL_H
#define FFX_ANIMATED_TRAIL_H

#include "p9_motion_types.h"

typedef struct {
    P9MotHead animation;
    P9Vec position[32];  /* 0x010: most recent sample is at head */
    u8 startColor[4], endColor[4];
    float startScale, endScale;
    float spacing;
    int head;
    int steps;           /* 0x228: maximum number of primitives to draw */
} AnimatedTrail;

#endif
