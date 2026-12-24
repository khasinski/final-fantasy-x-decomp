#include "model_particle_scene.h"

extern ParticleScene9351 *g_scene_work;
extern void effect_screen_fade_gray_start(ParticleTransition *, float, float, int, int);

void hellfire_restore_gray_fade(void)
{
    effect_screen_fade_gray_start(&g_scene_work->transitions[1], 0.5f, 1.0f, 0x1E, 0);
}
