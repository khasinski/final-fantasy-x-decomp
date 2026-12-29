#include "shared/battle/resident_api.h"
#include "scene_work.h"

void effect_color_flash_start(void *flash, int duration);

void dark_bahamut_summon_intro_flash_start(void)
{
    DarkBahamutWork *work = g_scene_work;
    ColorTrack *flash;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    flash = &work->flashes[0];
    flash->start[0] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[2] = 0xFF;
    flash->start[3] = 0x80;
    flash->end[0] = 0xFF;
    flash->end[1] = 0xFF;
    flash->end[2] = 0xFF;
    flash->blend = 0x48;
    flash->end[3] = 0;
    flash->delay = 0;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x28);
}
