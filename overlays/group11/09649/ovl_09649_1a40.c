#include "particle_draw_setup.h"

extern ParticleScene9649 *D_01B0B1F8;

void hellfire_draw_state_init(void)
{
    InitParticleDraw(&D_01B0B1F8->draw);
}
