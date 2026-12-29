#ifndef FFX_SHAPE_PARTICLE_H
#define FFX_SHAPE_PARTICLE_H

#include "shared/motion/effect_motion_types.h"

/* Common prefix of particles returned by the battle effect allocators. */
typedef struct {
    ShapePlayer animation;
    u8 pad0C[4];
    float position[4];
    float velocity[3], angle;
    float scale;
    float zOffset;              /* 0x34 added to the depth in view space, see FlightParticle in 09224 */
    int life, colorDuration, colorFrame;
    ShapeColor startColor, endColor;
} ShapeParticle;

#endif
