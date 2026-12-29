#include "common.h"
#include "slice_api.h"

extern PairedScene *g_scene;
extern void zanmato_screen_overlay_sync_cam(P8PObj *);

void zanmato_screen_overlay_start(void)
{
    P8PObj *overlay = &g_scene->particles.objects[2];
    float scale = effect_camera_get_depth_scale() * 0.0005f;

    particle_mgr_start(g_particle_mgr, overlay, 2, scale, 0, 0, 0);
    overlay->mode = 2;
    overlay->on_tick = zanmato_screen_overlay_sync_cam;
}

void zanmato_screen_fade_out_start(void)
{
    PairedScene *scene = g_scene;
    ColorTrack *flash = &scene->effects.screen.flashes[2];

    flash->start[3] = 0x80;
    flash->start[2] = 0x80;
    flash->start[1] = 0x80;
    flash->start[0] = 0x80;
    flash->end[0] = 0x80;
    flash->end[1] = 0x80;
    flash->end[2] = 0x80;
    flash->end[3] = 0;
    flash->delay = 0x28;
    flash->blend = 0x48;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x14);
    effect_screen_fade_gray_start(&scene->effects.screen.fades[2], 0.5f, 1.0f, 0x1E, 0x6E);
}

void zanmato_finisher_flash_start(void)
{
    PairedScene *scene = g_scene;
    ColorTrack *flash = &scene->effects.screen.flashes[2];

    flash->end[2] = 0xFF;
    flash->end[1] = 0xFF;
    flash->end[0] = 0xFF;
    flash->end[3] = 0x80;
    flash->blend = 0x48;
    flash->start[3] = 0;
    flash->start[2] = 0;
    flash->start[1] = 0;
    flash->start[0] = 0;
    flash->fix = 0;
    flash->delay = 0x14;
    effect_color_flash_start(flash, 0x1E);
    flash->hold = 1;

    flash = &scene->effects.screen.flashes[3];
    flash->start[2] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[0] = 0xFF;
    flash->start[3] = 0x80;
    flash->blend = 0x48;
    flash->end[3] = 0;
    flash->end[2] = 0;
    flash->end[1] = 0;
    flash->end[0] = 0;
    flash->fix = 0;
    flash->delay = 0x33;
    effect_color_flash_start(flash, 0x1E);

    effect_screen_fade_gray_start(&scene->effects.screen.fades[2], 0.5f, 1.0f, 0x1E, 0x28);
}
