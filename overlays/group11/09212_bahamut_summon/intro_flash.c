#include "shared/particle/trail/model_trail.h"
#include "shared/draw/screen/screen_projection.h"
#include "common.h"
#include "shared/battle/effect_api.h"
#include "shared/battle/resident_api.h"

extern FadeScene *g_scene_work;

void bahamut_summon_intro_flash_zoom_start(void)
{
    FadeScene *scene;
    ColorTrack *flash;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    scene = g_scene_work;
    flash = &scene->flashes[0];
    flash->start[0] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[2] = 0xFF;
    flash->start[3] = 0;
    flash->end[0] = 0xFF;
    flash->end[1] = 0xFF;
    flash->end[2] = 0xFF;
    flash->end[3] = 0x80;
    flash->blend = 0x48;
    flash->delay = 0x5A;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x14);
    flash = &scene->flashes[1];
    flash->start[0] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[2] = 0xFF;
    flash->start[3] = 0x80;
    flash->end[0] = 0xFF;
    flash->end[1] = 0xFF;
    flash->end[2] = 0xFF;
    flash->end[3] = 0;
    flash->blend = 0x48;
    flash->delay = 0x6E;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x28);
    {
        ScreenProjection *p = (ScreenProjection *)((u8 *)scene + 0xD80);
        p->rgba[0] = 0x80;
        p->rgba[1] = 0x80;
        p->rgba[2] = 0x80;
        p->rgba[3] = 0x50;
        p->mode = 2;
        p->target = 0x80;
        p->params[0] = 0.01f;
        p->params[1] = 0.04f;
        p->params[2] = 0.02f;
        p->actor = 0;
        p->startDelay = 0;
        effect_zoom_blur_start(p, 0x6E);
    }
}
