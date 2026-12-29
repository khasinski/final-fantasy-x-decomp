#include "group11/09474_yojimbo_summon/yojimbo_scene.h"
#include "shared/battle/resident_api.h"

extern void effect_color_flash_start(void *, int);
extern void effect_screen_fade_gray_start(void *, float, float, int, int);

void yojimbo_summon_short_fade_flash_in(void)
{
    YojimboWork *work = g_scene;
    ColorTrack *flash;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(&work->fade, 1.0f, 0.3f, 1, 0);
    flash = &work->flash;
    flash->start[3] = 0x80;
    flash->start[2] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[0] = 0xFF;
    flash->end[0] = 0xFF;
    flash->end[1] = 0xFF;
    flash->end[2] = 0xFF;
    flash->end[3] = 0;
    flash->delay = 0;
    flash->blend = 0x44;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x14);
}
