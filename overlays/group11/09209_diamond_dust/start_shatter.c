#include "shared/diamond_dust_scene.h"
#include "shared/battle/effect_api.h"

extern DiamondDustScene *g_scene_work;
extern void diamond_dust_shards_update_task(P8Task *);

void diamond_dust_shatter_start(void)
{
    DiamondDustScene *scene = g_scene_work;
    ColorTrack *flash = &scene->shatterFlash;
    BlurTrack *blur;
    P8Task *task;

    flash->start[2] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[0] = 0xFF;
    flash->start[3] = 0x80;
    flash->end[0] = 0xFF;
    flash->end[1] = 0xFF;
    flash->end[2] = 0xFF;
    flash->end[3] = 0;
    flash->delay = 0;
    flash->blend = 0x48;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x18);

    blur = &scene->shatterBlur;
    blur->onFinish = 0;
    blur->start = 0x50;
    blur->end = 0x14;
    blur->delay = 0;
    effect_screen_blur_start(blur, 0x5A);

    scene->shardsDamageCountdown = 0xC;
    task = effect_task_alloc(diamond_dust_shards_update_task);
    scene->shardsTask = task;
    effect_task_enqueue(task);
}
