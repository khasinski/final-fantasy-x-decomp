#include "../frame_particle.h"

extern FrameParticle D_01D01BC0[64];

FrameParticle *regurgitate_debris_alloc(void)
{
    return free_frame_particle(D_01D01BC0, 64);
}
