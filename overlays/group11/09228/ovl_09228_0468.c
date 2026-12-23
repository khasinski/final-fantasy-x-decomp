#include "../frame_particle.h"

extern FrameParticle D_01D01BC0[64];

void regurgitate_debris_clear(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_01D01BC0[i].frame = -1;
    }
}
