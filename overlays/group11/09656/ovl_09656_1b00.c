#include "particle_draw_setup.h"

extern ParticleScene9607 *D_01B0A988;

void hellfire_draw_state_init(void)
{
    InitParticleDraw(&D_01B0A988->draw);
}
