#include "common.h"

#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "shared/blitz_ace_scene.h"

extern void blitz_ace_speedlines_update(P8PObj *);

void blitz_ace_kick_pose_start(void)
{
    BlitzAceWork *w = g_scene_work;
    struct Chr *ball;
    P8PObj *lines;

    copy_vec(&w->casterPosition, &w->origin);
    w->casterPosition.f[1] -= 40.0f;
    ball = effect_target_get_handle(1);
    if (w->partnerModel != -1) {
        Ch_BindToElem(ball, 0, 0);
    }
    Ch_BindToElem(ball, effect_target_get_handle(-1), 18);
    lines = &w->particles[7];
    particle_mgr_start(&g_particle_mgr, lines, 7, 0.001f, 0, 0, 0);
    lines->on_tick = blitz_ace_speedlines_update;
    lines->mode = 2;
    lines->param.countdown = 6;
    Ch_SetHideEffect(effect_target_get_weapon_handle(-1, 0), 1);
}
