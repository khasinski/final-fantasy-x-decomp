#include "common.h"
#include "shared/yojimbo_scene.h"
#include "shared/battle/resident_api.h"

void effect_screen_fade_gray_start(void *fade, float from, float to, int frames, int delay);

void yojimbo_summon_darken_focus_start(void)
{
    YojimboWork *w = g_scene;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(&w->fade, 1.0f, 0.5f, 0x1E, 0);
}
