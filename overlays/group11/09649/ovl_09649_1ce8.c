#include "model_particle_scene.h"
#include "ovl_resident.h"

extern ParticleScene9649 *D_01B0B1F8;
extern void effect_screen_fade_gray_start(void *, int, int, float, float);

void hellfire_short_darken_focus_start(void)
{
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(D_01B0B1F8->effect, 20, 0, 1.0f, 0.5f);
}
