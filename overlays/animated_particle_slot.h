#ifndef FFX_ANIMATED_PARTICLE_SLOT_H
#define FFX_ANIMATED_PARTICLE_SLOT_H

#include "common.h"

/* The embedded player occupies exactly 12 bytes. The next word is the
 * particle's base scale and is written by the emitter. */
typedef struct {
    u8 *data;
    s32 playing;
    s16 frame;
    s16 timer;
} ParticleSlotAnimation;

typedef union {
    u32 packed;
    u8 rgba[4];
} ParticleSlotColor;

typedef struct {
    float pos[4];
    float velocity[3], angle;         /* 0x10: angle occupies the W lane */
    float acceleration[3], accelerationScale;
    ParticleSlotAnimation animation; /* 0x30 */
    float baseScale, scaleFactor;    /* 0x3C, 0x40 */
    float zOffset, angularVelocity;
    s32 life, colorDuration, colorFrame;
    s32 scaleDuration, scaleFrame, delay;
    ParticleSlotColor startColor, endColor;
    s32 active;
    u16 flags;
    u8 pad72[0x0E];
} AnimatedParticleSlot;              /* 0x80 */

#endif
