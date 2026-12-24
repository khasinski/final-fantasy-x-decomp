#include "common.h"
#include "externs.h"


extern void zanmato_screen_overlay_sync_cam(void *);

void zanmato_screen_overlay_start(void)
{
    u8 *sub = g_state_db20 + 0x260;
    float s = effect_camera_get_depth_scale() * 0.0005f;

    particle_mgr_start(g_particle_mgr, sub, 2, 0, 0, 0, s);
    {
        u32 two = 2;
        void *fn = zanmato_screen_overlay_sync_cam;
        sub[0x126] = two;
        *(void **)(sub + 0x104) = fn;
    }
}

void zanmato_screen_fade_out_start(void)
{
    u8 *st = g_state_db20;
    u8 *sub = st + 0x15D0;

    sub[0x83] = 0x80;
    sub[0x82] = 0x80;
    sub[0x81] = 0x80;
    sub[0x80] = 0x80;
    sub[0x84] = 0x80;
    sub[0x85] = 0x80;
    sub[0x86] = 0x80;
    {
        u32 c28 = 0x28;
        u32 c48 = 0x48;
        *(u32 *)(sub + 0x88) = c28;
        sub[0x98] = c48;
    }
    sub[0x87] = 0;
    sub[0x99] = 0;
    effect_color_flash_start(sub, 0x14);
    effect_screen_fade_gray_start(st + 0x1830, 0x1E, 0x6E, 0.5f, 1.0f);
}

void zanmato_finisher_flash_start(void)
{
    u8 *st = g_state_db20;
    u8 *sub = st + 0x15D0;

    sub[0x86] = 0xFF;
    sub[0x85] = 0xFF;
    sub[0x84] = 0xFF;
    sub[0x87] = 0x80;
    sub[0x98] = 0x48;
    sub[0x83] = 0;
    sub[0x82] = 0;
    sub[0x81] = 0;
    sub[0x80] = 0;
    sub[0x99] = 0;
    *(u32 *)(sub + 0x88) = 0x14;
    effect_color_flash_start(sub, 0x1E);
    *(u32 *)(sub + 0x94) = 1;

    sub = st + 0x1670;
    sub[0x82] = 0xFF;
    sub[0x81] = 0xFF;
    sub[0x80] = 0xFF;
    sub[0x83] = 0x80;
    sub[0x98] = 0x48;
    sub[0x87] = 0;
    sub[0x86] = 0;
    sub[0x85] = 0;
    sub[0x84] = 0;
    sub[0x99] = 0;
    *(u32 *)(sub + 0x88) = 0x33;
    effect_color_flash_start(sub, 0x1E);

    effect_screen_fade_gray_start(st + 0x1830, 0x1E, 0x28, 0.5f, 1.0f);
}
