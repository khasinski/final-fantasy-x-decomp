#include "model_particle_scene.h"

extern ParticleScene9607 *g_scene_work;

void Sg_SetFocus(int a0, int a1);
void effect_screen_fade_gray_start(void *a0, int a1, int a2, float f0, float f1);

void hellfire_short_darken_focus_start(void)
{
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(g_scene_work->effect, 0x14, 0, 1.0f, 0.5f);
}
