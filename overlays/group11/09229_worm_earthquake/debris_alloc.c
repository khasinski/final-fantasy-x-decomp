#include "shared/particle/frame_particle.h"

extern FrameParticle g_debris_particles[128];

FrameParticle *earthquake_debris_alloc(void)
{
    return free_frame_particle(g_debris_particles, 128);
}
