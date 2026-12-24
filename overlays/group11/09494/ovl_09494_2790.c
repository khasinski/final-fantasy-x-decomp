#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
#include "scene.h"

extern int g_limit_mode;

extern void Ch_SetDirF(struct Chr *, float);
extern void effect_target_set_pos(int, void *);
extern void effect_copy_screen_camera_mtx(void *, void *);
extern float effect_camera_get_depth_scale(void);

void blitz_ace_ball_clear_mtx(void)
{
    effect_target_set_org_mtx(1, 0);
}

void blitz_ace_place_partner(void)
{
    BlitzAceUwWork *w = g_scene_work;
    float a;
    float b;
    struct Chr *h;

    effect_target_set_pos(2, &w->origin);
    a = w->yaw + 2.3561945f;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    h = effect_target_get_handle(2);
    b = 4.712389f - a;
    if (b > 3.1415927f) {
        b -= 6.2831855f;
    } else if (b < -3.1415927f) {
        b += 6.2831855f;
    }
    Ch_SetDirF(h, b);
}

void blitz_ace_speedlines_update(P8PObj *o)
{
    float screen_mtx[4][4];
    float camera_mtx[4][4];
    float off[4];
    float s;

    effect_copy_screen_camera_mtx(screen_mtx, camera_mtx);
    sceVu0InversMatrix(o->basis.matrix, camera_mtx);
    off[0] = 0.0f;
    off[1] = 0.0f;
    off[2] = 5.0f;
    off[3] = 1.0f;
    sceVu0ApplyMatrix(&o->trans, o->basis.matrix, off);
    o->trans.f[3] = 1.0f;
    s = effect_camera_get_depth_scale() * 0.001f;
    o->scale.f[3] = s;
    o->scale.f[2] = s;
    o->scale.f[1] = s;
    o->scale.f[0] = s;
    if (o->frame >= 0x1C) {
        int a;
        if (o->param.countdown > 0) {
            o->param.countdown--;
        }
        a = (o->param.countdown << 12) / 6;
        o->channels[3] = a;
        o->channels[2] = a;
        o->channels[1] = a;
        o->channels[0] = a;
    }
}

void blitz_ace_uw_kick_pose_start(void)
{
    BlitzAceUwWork *w = g_scene_work;
    P8PObj *s;
    struct Chr *h;

    copy_vec(&w->casterPosition, &w->origin);
    h = effect_target_get_handle(1);
    if (w->partnerModel != -1) {
        Ch_BindToElem(h, 0, 0);
    }
    s = &w->particles[7];
    Ch_BindToElem(h, effect_target_get_handle(-1), 0x12);
    particle_mgr_start(&g_particle_mgr, s, 7, 0, 0, 0, 0.001f);
    s->on_tick = blitz_ace_speedlines_update;
    s->mode = 2;
    s->param.countdown = 6;
}

int blitz_ace_is_kick_timed_miss(void)
{
    return g_limit_mode == 0;
}

void blitz_ace_track_ball_opt6_once(P8PObj *o)
{
    effect_target_get_opt_pos(1, 6, &o->trans);
    o->on_tick = 0;
}

void blitz_ace_kick_flash_start(void)
{
    BlitzAceUwWork *w = g_scene_work;
    P8PObj *s = &w->particles[5];

    particle_mgr_start(&g_particle_mgr, s, 5, 12, 0, 0, 0.007f);
    s->rot.f[0] = 0.785398185f;
    s->on_tick = blitz_ace_track_ball_opt6_once;
    s->rot.f[1] = w->yaw;
}

void blitz_ace_ball_unbind(void)
{
    Ch_BindToElem(effect_target_get_handle(1), 0, 0);
}

void blitz_ace_speedlines_stop(void)
{
    particle_mgr_free(&g_particle_mgr, &g_scene_work->particles[7]);
}
