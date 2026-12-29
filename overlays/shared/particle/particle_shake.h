#ifndef FFX_PARTICLE_SHAKE_H
#define FFX_PARTICLE_SHAKE_H

#include "common.h"

/* Each channel evaluates its own three controls at the same phase.
 * The sign alternates with the frame counter. The callback runs before
 * bit 2 is checked, so it can keep the task alive for another cycle. */
typedef struct ParticleShake ParticleShake;
struct ParticleShake {
    void (*onFinish)(ParticleShake *);
    float curve[2][3];
    float phase, increment;
    s32 delay, remaining;
    u16 flags;
    u8 pad2E[2];
};

#endif
