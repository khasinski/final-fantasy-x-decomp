#ifndef FFX_PARTICLE_KEY_H
#define FFX_PARTICLE_KEY_H

#include "ffx/types.h"

/* VU0 macro-mode RNG: returns a uniform float in [0, 1). */
static inline float particleKeyRandom(void) {
    float a;

    __asm__ volatile(
        "addi     $8, $0, -1\n\t"
        "qmtc2.ni $8, $vf2\n\t"
        "vrxor    R, $vf2x\n\t"
        "vitof0.x $vf2, $vf2\n\t"
        "vrnext.x $vf1, R\n\t"
        "vadd.x   $vf1, $vf1, $vf2\n\t"
        "qmfc2.ni %0, $vf1"
        : "=r"(a)
        :
        : "$8"
    );
    return a;
}

static inline void *particleKeyTarget(ScriptWork *base, s32 offset)
{
    return base->data + offset;
}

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
