#include "common.h"

#include "shared/math/vector_ops.h"
#include "shared/blitz_ace_scene.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

void blitz_ace_ball_toss_init(void)
{
    float start_pos[4];
    float rot[4];
    float offset[4];
    BlitzAceWork *w = g_scene_work;
    P8Vec *origin = &w->origin;
    float a;
    P8Mtx *matrix;

    copy_vec(start_pos, origin);
    rot[0] = 0.0f;
    a = w->yaw + 2.3561945f;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    rot[1] = a;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    offset[0] = 0.0f;
    offset[1] = -17.0f;
    offset[2] = 100.0f;
    offset[3] = 1.0f;
    vec3_add_rotated_offset(rot, start_pos, offset);
    copy_vec(&w->pathStart, start_pos);
    copy_vec(&w->pathEnd, origin);
    offset[0] = 0.0f;
    offset[1] = -40.0f;
    offset[2] = -10.0f;
    offset[3] = 1.0f;
    vec3_add_rotated_offset(rot, &w->pathEnd, offset);
    matrix = &w->ballMatrix;
    w->pathFrames = 45;
    w->ballRotation.f[0] = 0.0f;
    w->ballRotation.f[1] = rot[1];
    w->ballRotation.f[2] = 0.0f;
    w->ballRotation.f[3] = 0.0f;
    effect_target_make_scale_rot_mtx(1, matrix, &w->ballRotation);
    copy_vec(&w->ballMatrix.r[3], start_pos);
    copy_vec(&w->ballPosition, start_pos);
    effect_target_set_org_mtx(1, matrix);
}
