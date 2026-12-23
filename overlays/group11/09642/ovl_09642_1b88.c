#include "scene.h"

#include "vector_ops.h"
#include "externs.h"
typedef __typeof__(((P8Vec *)0)->v) VecF;

extern Scene9642 *g_scene_work;

extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);

void shiva_summon_short_yuna_reposition_fade_out(void)
{
    VecF v0;
    VecF v1;
    Scene9642 *w = g_scene_work;
    float *py;
    float a;

    py = &w->poses[0].rotation.v.y;
    a = *py + 0.785398185f;
    if (a > 3.14159274f) {
        a -= 6.28318548f;
    } else if (a < -3.14159274f) {
        a += 6.28318548f;
    }
    *py = a;

    v0.x = 0.0f;
    v0.y = w->heading;
    v0.z = 0.0f;
    v0.w = 0.0f;
    v1.x = 25.0f;
    v1.y = 0.0f;
    v1.z = 15.0f;
    v1.w = 1.0f;
    vec3_add_rotated_offset(&v0, &w->poses[0].position.v, &v1);
    effect_target_make_scale_rot_mtx(0, w->transforms[0].r, &w->poses[0].rotation.v);
    copy_vec4_a3(&w->poses[2].rotation.v, &w->poses[0].rotation.v);
    copy_vec4_a3(&w->poses[2].position.v, &w->poses[0].position.v);
    effect_target_make_scale_rot_mtx(1, w->transforms[2].r, &w->poses[2].rotation.v);
    effect_screen_fade_gray_start(&w->fades[1], 0x1E, 0x55, 0.5f, 1.0f);
}
