#include "blur_track.h"
#include "color_track.h"
#include "p8_types.h"

extern u8 *g_scene_work;
extern void diamond_dust_shards_update_task(P8Task *);
extern void effect_color_flash_start(ColorTrack *, s32);
extern void effect_screen_blur_start(BlurTrack *, s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void diamond_dust_shatter_start(void) {
    u8 *base = g_scene_work;
    ColorTrack *p = (ColorTrack *)(base + 0x5BE0);
    BlurTrack *arr;
    P8Task *h;

    p->start[2] = 0xFF;
    p->start[1] = 0xFF;
    p->start[0] = 0xFF;
    p->start[3] = 0x80;
    p->end[0] = 0xFF;
    p->end[1] = 0xFF;
    p->end[2] = 0xFF;
    p->end[3] = 0;
    p->delay = 0;
    p->blend = 0x48;
    p->fix = 0;
    effect_color_flash_start(p, 0x18);

    arr = (BlurTrack *)(base + 0x5C9C);
    arr->onFinish = 0;
    arr->start = 0x50;
    arr->end = 0x14;
    arr->delay = 0;
    effect_screen_blur_start(arr, 0x5A);

    *(s32 *)(base + 0x6284) = 0xC;
    h = effect_task_alloc(diamond_dust_shards_update_task);
    *(void **)(base + 0x6270) = h;
    effect_task_enqueue(h);
}
