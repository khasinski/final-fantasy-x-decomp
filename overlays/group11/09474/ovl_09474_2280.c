#include "common.h"
#include "yojimbo_scene.h"

void Sg_SetFocus(int a0, int a1);
void effect_screen_fade_gray_start(void *a0, int a1, int a2, float f0, float f1);

void yojimbo_summon_fade_in(void)
{
    YojimboWork *w = g_scene;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(&w->fade, 0x1E, 0, 1.0f, 0.5f);
}
