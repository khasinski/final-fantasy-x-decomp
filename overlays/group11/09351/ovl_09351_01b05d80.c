#include "model_particle_scene.h"

extern ParticleScene9351 *D_01B0E828;
extern void effect_screen_fade_gray_start(ParticleTransition *, int, int, float, float);

void hellfire_restore_gray_fade(void)
{
    effect_screen_fade_gray_start(&D_01B0E828->transitions[1], 0x1E, 0, 0.5f, 1.0f);
}
