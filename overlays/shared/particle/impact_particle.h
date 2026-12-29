#ifndef FFX_IMPACT_PARTICLE_H
#define FFX_IMPACT_PARTICLE_H

#include "shared/battle/effect_types.h"
#include "shared/motion/effect_motion_types.h"

typedef struct {
    ShapePlayer animation;
    u8 pad0C[4];
    float position[4] __attribute__((aligned(16)));
    float velocity[4]; /* W holds the rotation angle. */
    float acceleration[4];
    ShapeColor startColor, endColor;
    float colorHold;
    u8 pad4C[4];
} ImpactMotion;

typedef struct {
    ImpactMotion motion;
    float scale, zOffset, floorY;
    int delay, colorDuration, colorFrame;
    int stopOnLastFrame, active;
} ImpactParticle; /* 0x70 */

typedef struct {
    ImpactMotion motion;
    float scale, startScale, endScale, zOffset, floorY;
    int delay, colorDuration, colorFrame;
    int scaleDuration, scaleFrame;
    int stopOnLastFrame, active;
} ScaledImpactParticle; /* 0x80 */

#endif
