#include "model_trail.h"
#include "ovl_resident.h"

extern CompactFadeScene *g_scene_work;

void effect_color_flash_start(ColorTrack *a0, int a1);

void dark_bahamut_summon_intro_flash_start(void)
{
    CompactFadeScene *scene = g_scene_work;
    ColorTrack *flash;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    flash = &scene->introFlash;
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
