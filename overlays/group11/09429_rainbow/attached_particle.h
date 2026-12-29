#ifndef FFX_09429_ATTACHED_PARTICLE_H
#define FFX_09429_ATTACHED_PARTICLE_H

#include "shared/effect_types.h"
#include "shared/effect_motion_types.h"

typedef struct {
    float offset[4];
    ShapePlayer animation;
    float baseScale, scaleFactor, zOffset;
    float angle, angularVelocity;
    int target, joint, life;
    int colorDuration, colorFrame;
    int growFrames, holdFrames, shrinkFrames, scaleFrame;
    int delay;
    ShapeColor startColor, endColor;
    int active;
    u16 flags;
    u8 pad66[10];
} AttachedParticle; /* 0x70 */

#endif
