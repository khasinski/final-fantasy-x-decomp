#include "common.h"

#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "scene.h"

extern float effect_target_get_width(int);

void blitz_ace_afterimage_start(void)
{
    BlitzAceWork *w = g_scene_work;
    w->afterimage = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}

void blitz_ace_afterimage_fade(void)
{
    BlitzAceWork *w = g_scene_work;
    op_et_weapon_afterimage_fade(w->afterimage);
    w->afterimage = -1;
}

void blitz_ace_uw_dash_start(void)
{
    BlitzAceWork *w = g_scene_work;
    P8PObj *dash = &w->particles[2];

    particle_mgr_start(&g_particle_mgr, dash, 2, 0.015f, 0, 0, 0);
    copy_vec(&dash->trans, &w->origin);
    dash->rot.f[1] = w->yaw;
    dash->trans.f[1] -= 0.5f;
    w->casterRotation.f[0] = 0.0f;
    w->casterRotation.f[1] = w->yaw;
    w->casterRotation.f[2] = 0.0f;
    w->casterRotation.f[3] = 0.0f;
    effect_target_make_scale_rot_mtx(-1, &w->casterMatrix, &w->casterRotation);
    copy_vec(&w->casterMatrix.r[3], &w->origin);
    copy_vec(&w->casterPosition, &w->origin);
    effect_target_set_org_mtx(-1, &w->casterMatrix);
    effect_screen_fade_gray_start(&w->fades[0], 30, 0, 1.0f, 0.5f);
}

void blitz_ace_uw_approach_target(void)
{
    BlitzAceWork *w = g_scene_work;
    float rotation[4];
    float offset[4];

    rotation[0] = 0.0f;
    rotation[1] = w->yaw;
    rotation[2] = 0.0f;
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = effect_target_get_width(0) + 35.0f;
    effect_target_get_pos(0, &w->approach, 0);
    vec3_add_rotated_offset(rotation, &w->approach, offset);
    copy_vec(&w->casterPosition, &w->approach);
}
