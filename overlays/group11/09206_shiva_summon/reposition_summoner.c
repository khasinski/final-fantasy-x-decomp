#include "three_pass_mesh_state.h"
#include "shared/math/effect_interpolation.h"
#include "shared/battle/effect_api.h"
extern MeshEffect09206 *g_scene_work;


void shiva_summon_yuna_reposition_fade_out(void)
{
    float v0[4];
    float v1[4];
    MeshEffect09206 *work = g_scene_work;
    float *s1;
    float *s0;

    wrap_angle(&work->poses[0].rotation.v.y, 0.7853982f);
    s1 = work->poses[0].position.f;
    v0[0] = 0.0f;
    v0[1] = work->heading;
    v0[2] = 0.0f;
    v0[3] = 0.0f;
    s0 = work->poses[0].rotation.f;
    v1[0] = 25.0f;
    v1[1] = 0.0f;
    v1[2] = 15.0f;
    v1[3] = 1.0f;
    vec3_add_rotated_offset(v0, s1, v1);
    effect_target_make_scale_rot_mtx(0, work->transforms[0].r, s0);
    copy_vec(work->poses[3].rotation.f, s0);
    copy_vec(work->poses[3].position.f, s1);
    effect_target_make_scale_rot_mtx(2, work->transforms[3].r, work->poses[3].rotation.f);
    effect_screen_fade_gray_start(&work->fades[1], 0.5f, 1.0f, 30, 0x55);
}
