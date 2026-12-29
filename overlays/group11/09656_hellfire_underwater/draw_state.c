#include "shared/particle_draw_setup.h"

extern ParticleScene9607 *g_scene_work;

void hellfire_draw_state_init(void)
{
    InitParticleDraw(&g_scene_work->draw);
}
