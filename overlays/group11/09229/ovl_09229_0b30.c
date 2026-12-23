#include "../frame_particle.h"

extern FrameParticle D_01D01EE0[128];

void earthquake_debris_clear(void)
{
    s32 i;
    for (i = 0; i < 128; i++) {
        D_01D01EE0[i].frame = -1;
    }
}
