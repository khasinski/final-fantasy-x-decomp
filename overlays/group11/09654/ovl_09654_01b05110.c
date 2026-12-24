#include "common.h"
#include "externs.h"


extern void zanmato_screen_slash_diag_sync_cam(void *);

void zanmato_slash_flash_start(void)
{
    u8 *st = g_state_db20;
    u8 *sub = st + 0x720;
    u8 *p;
    float s = effect_camera_get_depth_scale() * 0.0018f;

    particle_mgr_start(g_particle_mgr, sub, 6, 0, 0, 0, s);
    {
        u32 two = 2;
        void *fn = zanmato_screen_slash_diag_sync_cam;
        sub[0x126] = two;
        *(void **)(sub + 0x104) = fn;
    }

    p = st + 0x1490;
    p[0x86] = 0xFF;
    p[0x85] = 0xFF;
    p[0x84] = 0xFF;
    p[0x87] = 0x80;
    p[0x98] = 0x48;
    p[0x83] = 0;
    p[0x82] = 0;
    p[0x81] = 0;
    p[0x80] = 0;
    p[0x99] = 0;
    *(u32 *)(p + 0x88) = 4;
    effect_color_flash_start(p, 0x14);
    *(u32 *)(p + 0x94) = 1;

    p = st + 0x1530;
    p[0x82] = 0xFF;
    p[0x81] = 0xFF;
    p[0x80] = 0xFF;
    p[0x83] = 0x80;
    p[0x98] = 0x48;
    p[0x87] = 0;
    p[0x86] = 0;
    p[0x85] = 0;
    p[0x84] = 0;
    p[0x99] = 0;
    *(u32 *)(p + 0x88) = 0x19;
    effect_color_flash_start(p, 0x14);
}
