#include "common.h"
#include "slice_api.h"

extern PairedScene *g_scene;
extern void zanmato_screen_slash_diag_sync_cam(P8PObj *);

void zanmato_slash_flash_start(void)
{
    PairedScene *scene = g_scene;
    P8PObj *slash = &scene->particles.objects[6];
    ColorTrack *flash;
    float scale = effect_camera_get_depth_scale() * 0.0018f;

    particle_mgr_start(g_particle_mgr, slash, 6, scale, 0, 0, 0);
    slash->mode = 2;
    slash->on_tick = zanmato_screen_slash_diag_sync_cam;

    flash = &scene->effects.screen.flashes[0];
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
    flash->delay = 4;
    effect_color_flash_start(flash, 0x14);
    flash->hold = 1;

    flash = &scene->effects.screen.flashes[1];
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
    flash->delay = 0x19;
    effect_color_flash_start(flash, 0x14);
}
