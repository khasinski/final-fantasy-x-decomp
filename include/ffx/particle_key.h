#ifndef FFX_PARTICLE_KEY_H
#define FFX_PARTICLE_KEY_H

#include "ffx/types.h"
#include "vu0.h"

/* VU0 macro-mode RNG: returns a uniform float in [0, 1). */
static inline float particleKeyRandom(void) {
    float a;

    VU0_RAND_UNIT(a);
    return a;
}

static inline void *particleKeyTarget(ScriptWork *base, s32 offset)
{
    return base->data + offset;
}

/* Four-component keys use the property's slots for the destination.
 * The vector starts at +0x10 for quadword loads and +8 for doubleword loads. */
typedef struct ParticleKeyFloat4 {
    s32 frameTime;
    u8 pad4[12];
    float delta[4];
} ParticleKeyFloat4;

typedef struct ParticleKeyInt4 {
    s32 frameTime;
    u8 pad4[12];
    s32 delta[4];
} ParticleKeyInt4;

typedef struct ParticleKeyShort4 {
    s32 frameTime;
    u8 pad4[4];
    s16 delta[4];
} ParticleKeyShort4;

/* dst is a byte offset into ScriptWork.data, or -1 for scratch. */
typedef struct ParticleKeyFloat {
    s32 frameTime;
    s32 dst;
    u8 pad8[8];
    float delta[3];
    u8 pad1C[4];
    u8 range;
} ParticleKeyFloat;

typedef struct ParticleKeyByte {
    s32 frameTime;
    s32 dst;
    s8 delta[4];
    u8 range;
} ParticleKeyByte;

typedef struct ParticleKeyHalf {
    s32 frameTime;
    s32 dst;
    s16 delta[4];
    u8 range;
} ParticleKeyHalf;

#endif
