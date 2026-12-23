#include "../frame_particle.h"

extern FrameParticle D_01D01EE0[128];

FrameParticle *earthquake_debris_alloc(void)
{
    return free_frame_particle(D_01D01EE0, 128);
}
