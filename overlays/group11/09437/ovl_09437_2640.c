#include "common.h"

#include "vector_ops.h"
#include "scene.h"
#include "vu0.h"
#include "vu0_overlay.h"

void blitz_ace_ball_toss_init(void)
{
    float v0[4];
    float v1[4];
    float v2[4];
    BlitzAceWork *w = g_scene_work;
    P8Vec *origin = &w->origin;
    float a;
    P8Mtx *matrix;

    copy_vec(v0, origin);
    v1[0] = 0.0f;
    a = w->yaw + 2.3561945f;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    v1[1] = a;
    v1[2] = 0.0f;
    v1[3] = 0.0f;
    v2[0] = 0.0f;
    v2[1] = -17.0f;
    v2[2] = 100.0f;
    v2[3] = 1.0f;
    vec3_add_rotated_offset(v1, v0, v2);
    copy_vec(&w->pathStart, v0);
    copy_vec(&w->pathEnd, origin);
    v2[0] = 0.0f;
    v2[1] = -40.0f;
    v2[2] = -10.0f;
    v2[3] = 1.0f;
    vec3_add_rotated_offset(v1, &w->pathEnd, v2);
    matrix = &w->ballMatrix;
    w->ballFrames = 45;
    w->ballRotation.f[0] = 0.0f;
    w->ballRotation.f[1] = v1[1];
    w->ballRotation.f[2] = 0.0f;
    w->ballRotation.f[3] = 0.0f;
    effect_target_make_scale_rot_mtx(1, matrix, &w->ballRotation);
    copy_vec(&w->ballMatrix.r[3], v0);
    copy_vec(&w->ballPosition, v0);
    effect_target_set_org_mtx(1, matrix);
}
