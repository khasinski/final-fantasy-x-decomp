#include "common.h"

#include "shared/math/vector_ops.h"
#include "scene.h"

void blitz_ace_ball_toss_init(void)
{
    float position[4];
    float rotation[4];
    float offset[4];
    BlitzAceWork *w = g_scene_work;
    float a;

    copy_vec(position, &w->origin);
    rotation[0] = 0.0f;
    a = w->yaw + 2.3561945f;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    rotation[1] = a;
    rotation[2] = 0.0f;
    rotation[3] = 0.0f;
    offset[0] = 0.0f;
    offset[1] = 20.0f;
    offset[2] = 100.0f;
    offset[3] = 1.0f;
    vec3_add_rotated_offset(rotation, position, offset);
    copy_vec(&w->pathStart, position);
    copy_vec(&w->pathEnd, &w->origin);
    offset[0] = 0.0f;
    offset[1] = -20.0f;
    offset[2] = -10.0f;
    offset[3] = 1.0f;
    vec3_add_rotated_offset(rotation, &w->pathEnd, offset);
    w->pathFrames = 45;
    w->ballRotation.f[0] = 0.0f;
    w->ballRotation.f[1] = rotation[1];
    w->ballRotation.f[2] = 0.0f;
    w->ballRotation.f[3] = 0.0f;
    effect_target_make_scale_rot_mtx(1, &w->ballMatrix, &w->ballRotation);
    copy_vec(&w->ballMatrix.r[3], position);
    copy_vec(&w->ballPosition, position);
    effect_target_set_org_mtx(1, &w->ballMatrix);
}
