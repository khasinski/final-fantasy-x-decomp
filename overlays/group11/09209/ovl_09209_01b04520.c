#include "blur_track.h"
#include "color_track.h"
#include "common.h"

extern u8 *g_scene_work;
extern void diamond_dust_shards_update_task(void);
extern void effect_color_flash_start(ColorTrack *, s32);
extern void effect_screen_blur_start(BlurTrack *, s32);
extern s32 effect_task_alloc(void (*)(void));
extern void effect_task_enqueue(s32);

void diamond_dust_shatter_start(void)
{
    u8 *base = g_scene_work;
    s32 r;

    {
        ColorTrack *p = (ColorTrack *)(base + 0x5BE0);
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
    }
    {
        BlurTrack *p = (BlurTrack *)(base + 0x5C9C);
        p->onFinish = 0;
        p->start = 0x50;
        p->end = 0x14;
        p->delay = 0;
        effect_screen_blur_start(p, 0x5A);
    }

    *(s32 *)(base + 0x62A4) = 0xC;
    r = effect_task_alloc(diamond_dust_shards_update_task);
    *(s32 *)(base + 0x6270) = r;
    effect_task_enqueue(r);
}
