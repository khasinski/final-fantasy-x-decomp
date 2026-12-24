#include "scene.h"
#include "externs.h"
#include "vu0.h"

static __inline__ void copy_vec4_a3(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef __typeof__(((P8Vec *)0)->v) VecF;

extern int g_yuna_motion_seq_done;
extern int g_caster_motion_seq_done;
extern int g_cloak_motion_seq_done;
extern Scene9642 *g_scene_work;

extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern void effect_target_set_visible_appear(int, int);
extern void effect_target_set_org_mtx(int, void *);

void shiva_summon_short_init_state(void)
{
    VecF v0;
    VecF v1;
    VecF v2;
    Scene9642 *w = g_scene_work;

    effect_target_get_pos(0, &v0, 0);
    copy_vec4_a3(&w->origin.v, &v0);
    v1.x = 0.0f;
    v1.y = effect_target_get_yaw(0);
    v1.z = 0.0f;
    v1.w = 0.0f;
    copy_vec4_a3(&w->poses[0].rotation.v, &v1);
    copy_vec4_a3(&w->poses[0].position.v, &v0);
    effect_target_set_org_mtx(0, w->transforms[0].r);
    effect_target_make_scale_rot_mtx(0, w->transforms[0].r, &v1);
    copy_vec4_a3(&w->transforms[0].r[3].f, &w->poses[0].position.v);
    copy_vec4_a3(&w->poses[1].rotation.v, &v1);
    copy_vec4_a3(&w->poses[1].position.v, &v0);
    effect_target_set_org_mtx(-1, w->transforms[1].r);
    effect_target_make_scale_rot_mtx(-1, w->transforms[1].r, &v1);
    copy_vec4_a3(&w->transforms[1].r[3].f, &w->poses[1].position.v);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    effect_target_set_effect_level(-1, 0);
    w->heading = v1.y;
    copy_vec4_a3(&w->emissionPosition.v, &w->poses[0].position.v);
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 15.0f;
    vec3_add_rotated_offset(&v1, &w->emissionPosition.v, &v2);
    copy_vec4_a3(&w->restorePosition.v, &w->poses[0].position.v);
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 24.0f;
    vec3_add_rotated_offset(&v1, &w->restorePosition.v, &v2);
    w->finished = 0;
    g_yuna_motion_seq_done = 1;
    g_caster_motion_seq_done = 1;
    g_cloak_motion_seq_done = 1;
}
