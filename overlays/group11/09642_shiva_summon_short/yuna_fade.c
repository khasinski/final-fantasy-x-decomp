#include "scene_work.h"

#include "shared/math/vector_ops.h"
#include "target_api.h"
typedef __typeof__(((P8Vec *)0)->v) VecF;

extern Scene9642 *g_scene_work;

extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);

void shiva_summon_short_yuna_reposition_fade_out(void)
{
    VecF rot;
    VecF offset;
    Scene9642 *work = g_scene_work;
    float *yaw;
    float angle;

    yaw = &work->poses[0].rotation.v.y;
    angle = *yaw + 0.785398185f;
    if (angle > 3.14159274f) {
        angle -= 6.28318548f;
    } else if (angle < -3.14159274f) {
        angle += 6.28318548f;
    }
    *yaw = angle;

    rot.x = 0.0f;
    rot.y = work->heading;
    rot.z = 0.0f;
    rot.w = 0.0f;
    offset.x = 25.0f;
    offset.y = 0.0f;
    offset.z = 15.0f;
    offset.w = 1.0f;
    vec3_add_rotated_offset(&rot, &work->poses[0].position.v, &offset);
    effect_target_make_scale_rot_mtx(0, work->transforms[0].r, &work->poses[0].rotation.v);
    copy_vec4_a3(&work->poses[2].rotation.v, &work->poses[0].rotation.v);
    copy_vec4_a3(&work->poses[2].position.v, &work->poses[0].position.v);
    effect_target_make_scale_rot_mtx(1, work->transforms[2].r, &work->poses[2].rotation.v);
    effect_screen_fade_gray_start(&work->fades[1], 0.5f, 1.0f, 0x1E, 0x55);
}
