#ifndef FFX_BOUNCE_PARTICLE_H
#define FFX_BOUNCE_PARTICLE_H

#include "shared/battle/effect_types.h"
#include "shared/motion/effect_motion_types.h"

typedef struct BounceParticle BounceParticle;
struct BounceParticle {
    ShapePlayer animation;
    EffectVec pos;
    void (*update)(BounceParticle *);
    float vx, vy, vz;
    float fallSpeed, gravity, gravityFactor, friction, floorY;
    float angle, angularVelocity, scale;
    int life, colorDuration, colorFrame;
    ShapeColor startColor, endColor;
    int active;
    u16 flags;
};

#endif
