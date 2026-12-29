#include "shared/particle/model_particle_scene.h"
#include "shared/battle/resident_api.h"

extern ParticleScene9607 *g_scene_work;

void effect_screen_fade_gray_start(void *a0, float f0, float f1, int a1, int a2);

void hellfire_short_darken_focus_start(void)
{
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(g_scene_work->effect, 1.0f, 0.5f, 0x14, 0);
}
