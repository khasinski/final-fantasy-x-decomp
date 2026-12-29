#ifndef FFX_FRAME_PARTICLE_H
#define FFX_FRAME_PARTICLE_H

#include "common.h"

/* A negative frame of -1 marks a free slot. The renderer advances by 512 ticks. */
typedef struct {
    float position[4];
    float scale;
    u16 timer;
    s16 frame;
    u8 pad18[8];
} FrameParticle;

static inline FrameParticle *free_frame_particle(FrameParticle *pool, int count)
{
    int i;
    for (i = 0; i < count; i++, pool++) {
        if (pool->frame == -1)
            return pool;
    }
    return 0;
}

#endif
