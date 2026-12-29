#include "shared/particle/frame_particle.h"

extern FrameParticle g_debris_particles[64];

void regurgitate_debris_clear(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        g_debris_particles[i].frame = -1;
    }
}
