#include "common.h"

#include "shared/math/vector_ops.h"
#include "shared/blitz_ace_scene.h"

void blitz_ace_dash_start(void)
{
    BlitzAceWork *w = g_scene_work;
    P8PObj *dash = &w->particles[10];
    P8Vec *origin;
    P8Mtx *matrix;

    particle_mgr_start(&g_particle_mgr, dash, 10, 0.015f, 0, 0, 0);
    origin = &w->origin;
    copy_vec(&w->particles[10].trans, origin);
    dash->rot.f[1] = w->yaw;
    dash->trans.f[1] -= 0.5f;
    matrix = &w->casterMatrix;
    w->casterRotation.f[0] = 0.0f;
    w->casterRotation.f[1] = w->yaw;
    w->casterRotation.f[2] = 0.0f;
    w->casterRotation.f[3] = 0.0f;
    effect_target_make_scale_rot_mtx(-1, matrix, &w->casterRotation);
    copy_vec(&w->casterMatrix.r[3], origin);
    copy_vec(&w->casterPosition, origin);
    effect_target_set_org_mtx(-1, matrix);
    effect_screen_fade_gray_start(&w->fades[0], 1.0f, 0.5f, 30, 0);
}
