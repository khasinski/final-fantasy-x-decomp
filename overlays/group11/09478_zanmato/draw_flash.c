#include "shared/battle/attack/paired_scene.h"
#include "shared/zanmato_effect_runtime.h"

extern Scene9478 *g_scene;
extern void zanmato_screen_overlay_sync_cam(P8PObj *);

extern int particle_mgr_start(void *, void *, s32, float, s32, s32, s32);
extern void effect_target_get_bone_pos(s32, s32, s32, void *);

void zanmato_draw_flash_start(void)
{
    Scene9478 *base = g_scene;
    P8PObj *particle = &base->scene.particles.objects[8];
    ScreenProjection *zoom_blur;
    float scale = effect_camera_get_depth_scale() * 0.0022f;

    particle_mgr_start(g_particle_mgr, particle, 8, scale, 0, 0, 0);
    particle->mode = 2;
    particle->on_tick = zanmato_screen_overlay_sync_cam;

    particle = &base->scene.particles.objects[1];
    particle_mgr_start(g_particle_mgr, particle, 1, 0.005f, 0, 0, 0);
    particle->rot.v.y = base->scene.heading;
    effect_target_get_bone_pos(-1, 0x73, 0, base->scene.particles.objects[1].trans.f);

    zoom_blur = &base->scene.effects.screen.projections[0];
    zoom_blur->rgba[0] = 0x80;
    zoom_blur->rgba[1] = 0x80;
    zoom_blur->rgba[2] = 0x80;
    zoom_blur->rgba[3] = 0x30;
    zoom_blur->mode = 4;
    zoom_blur->target = 0;
    zoom_blur->w110 = 0;
    zoom_blur->params[0] = 0.025f;
    zoom_blur->params[1] = 0.025f;
    zoom_blur->params[2] = 0.025f;
    effect_zoom_blur_start(zoom_blur, 0x50);
}
