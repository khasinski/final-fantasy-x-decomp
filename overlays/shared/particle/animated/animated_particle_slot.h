#ifndef FFX_ANIMATED_PARTICLE_SLOT_H
#define FFX_ANIMATED_PARTICLE_SLOT_H

#include "shared/motion/effect_motion_types.h"

typedef struct {
    float pos[4];
    float velocity[3], angle;         /* 0x10: angle occupies the W lane */
    float acceleration[3], accelerationScale;
    ShapePlayer animation; /* 0x30 */
    float baseScale, scaleFactor;    /* 0x3C, 0x40 */
    float zOffset, angularVelocity;
    s32 life, colorDuration, colorFrame;
    s32 scaleDuration, scaleFrame, delay;
    ShapeColor startColor, endColor;
    s32 active;
    u16 flags;
    u8 pad72[0x0E];
} AnimatedParticleSlot;              /* 0x80 */

#endif
