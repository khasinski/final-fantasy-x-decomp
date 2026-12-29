#include "shared/particle/frame_particle.h"

extern FrameParticle g_debris_particles[128];

void earthquake_debris_clear(void)
{
    s32 i;
    for (i = 0; i < 128; i++) {
        g_debris_particles[i].frame = -1;
    }
}
