#include "three_pass_mesh_state.h"

#include "vector_ops.h"
extern MeshEffect09206 *g_scene_work;

extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void effect_screen_fade_gray_start(P8Fade *, s32, s32, float, float);

static inline void wrap_angle(float *p, float d) {
    float a = *p + d;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *p = a;
}

void shiva_summon_yuna_reposition_fade_out(void)
{
    float v0[4];
    float v1[4];
    MeshEffect09206 *s2 = g_scene_work;
    float *s1;
    float *s0;

    wrap_angle(&s2->poses[0].rotation.v.y, 0.7853982f);
    s1 = s2->poses[0].position.f;
    v0[0] = 0.0f;
    v0[1] = s2->heading;
    v0[2] = 0.0f;
    v0[3] = 0.0f;
    s0 = s2->poses[0].rotation.f;
    v1[0] = 25.0f;
    v1[1] = 0.0f;
    v1[2] = 15.0f;
    v1[3] = 1.0f;
    vec3_add_rotated_offset(v0, s1, v1);
    effect_target_make_scale_rot_mtx(0, s2->transforms[0].r, s0);
    copy_vec(s2->poses[3].rotation.f, s0);
    copy_vec(s2->poses[3].position.f, s1);
    effect_target_make_scale_rot_mtx(2, s2->transforms[3].r, s2->poses[3].rotation.f);
    effect_screen_fade_gray_start(&s2->fades[1], 30, 0x55, 0.5f, 1.0f);
}
