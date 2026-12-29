#include "group11/09209_diamond_dust/diamond_dust_scene_work.h"

extern void diamond_dust_shards_update_task(P8Task *);
extern void effect_color_flash_start(ColorTrack *, s32);
extern void effect_screen_blur_start(BlurTrack *, s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void diamond_dust_shatter_start(void) {
    DiamondDustWork *work = g_scene_work;
    ColorTrack *flash = &work->flashes[1];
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

    blur = &work->blurs[1];
    blur->onFinish = 0;
    blur->start = 0x50;
    blur->end = 0x14;
    blur->delay = 0;
    effect_screen_blur_start(blur, 0x5A);

    work->damageDelay = 12;
    task = effect_task_alloc(diamond_dust_shards_update_task);
    work->shardTask = task;
    effect_task_enqueue(task);
}
