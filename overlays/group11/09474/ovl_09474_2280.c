#include "common.h"
#include "yojimbo_scene.h"
#include "ovl_resident.h"

void effect_screen_fade_gray_start(void *fade, int frames, int delay, float from, float to);

void yojimbo_summon_darken_focus_start(void)
{
    YojimboWork *w = g_scene;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(&w->fade, 0x1E, 0, 1.0f, 0.5f);
}
