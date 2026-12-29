#include "shared/battle/attack/paired_scene.h"
#include "particle_manager_api.h"

extern Scene9478 *g_scene;
extern void zanmato_screen_slash_sync_cam(P8PObj *);

extern void particle_mgr_start(void *, void *, s32, float, s32, s32, s32);

void zanmato_screen_slash_blur_start(void)
{
    Scene9478 *base = g_scene;
    P8PObj *particle = &base->scene.particles.objects[7];
    ScreenProjection *zoom_blur;
    float scale = effect_camera_get_depth_scale() * 0.0018f;

    particle_mgr_start(g_particle_mgr, particle, 7, scale, 0, 0, 0);
    particle->on_tick = zanmato_screen_slash_sync_cam;
    particle->mode = 2;

    zoom_blur = &base->scene.effects.screen.projections[1];
    zoom_blur->rgba[0] = 0x80;
    zoom_blur->rgba[1] = 0x80;
    zoom_blur->rgba[2] = 0x80;
    zoom_blur->rgba[3] = 0x30;
    zoom_blur->mode = 4;
    zoom_blur->target = 0;
    zoom_blur->startDelay = 0;
    zoom_blur->params[0] = 0.025f;
    zoom_blur->params[1] = 0.025f;
    zoom_blur->params[2] = 0.025f;
    effect_zoom_blur_start(zoom_blur, 0x3C);
}
