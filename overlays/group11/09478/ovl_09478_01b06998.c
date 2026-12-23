#include "paired_scene.h"
#include "externs.h"

extern Scene9478 *g_state_ptr;
extern void zanmato_screen_overlay_sync_cam(P8PObj *);

extern int particle_mgr_start(void *, void *, s32, s32, s32, s32, float);
extern void effect_target_get_bone_pos(s32, s32, s32, void *);

void zanmato_draw_flash_start(void)
{
    Scene9478 *base = g_state_ptr;
    P8PObj *p1 = &base->scene.particles.objects[8];
    ScreenProjection *p2;
    float s = effect_camera_get_depth_scale() * 0.0022f;

    particle_mgr_start(g_sym_1a8, p1, 8, 0, 0, 0, s);
    p1->mode = 2;
    p1->on_tick = zanmato_screen_overlay_sync_cam;

    p1 = &base->scene.particles.objects[1];
    particle_mgr_start(g_sym_1a8, p1, 1, 0, 0, 0, 0.005f);
    p1->rot.v.y = base->scene.heading;
    effect_target_get_bone_pos(-1, 0x73, 0, base->scene.particles.objects[1].trans.f);

    p2 = &base->scene.effects.screen.projections[0];
    p2->rgba[0] = 0x80;
    p2->rgba[1] = 0x80;
    p2->rgba[2] = 0x80;
    p2->rgba[3] = 0x30;
    p2->mode = 4;
    p2->target = 0;
    p2->w110 = 0;
    p2->params[0] = 0.025f;
    p2->params[1] = 0.025f;
    p2->params[2] = 0.025f;
    effect_zoom_blur_start(p2, 0x50);
}
