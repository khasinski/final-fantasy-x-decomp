#include "scene_work.h"
#include "target_api.h"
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
    VecF pos;
    VecF rot;
    VecF offset;
    Scene9642 *work = g_scene_work;

    effect_target_get_pos(0, &pos, 0);
    copy_vec4_a3(&work->origin.v, &pos);
    rot.x = 0.0f;
    rot.y = effect_target_get_yaw(0);
    rot.z = 0.0f;
    rot.w = 0.0f;
    copy_vec4_a3(&work->poses[0].rotation.v, &rot);
    copy_vec4_a3(&work->poses[0].position.v, &pos);
    effect_target_set_org_mtx(0, work->transforms[0].r);
    effect_target_make_scale_rot_mtx(0, work->transforms[0].r, &rot);
    copy_vec4_a3(&work->transforms[0].r[3].f, &work->poses[0].position.v);
    copy_vec4_a3(&work->poses[1].rotation.v, &rot);
    copy_vec4_a3(&work->poses[1].position.v, &pos);
    effect_target_set_org_mtx(-1, work->transforms[1].r);
    effect_target_make_scale_rot_mtx(-1, work->transforms[1].r, &rot);
    copy_vec4_a3(&work->transforms[1].r[3].f, &work->poses[1].position.v);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    effect_target_set_effect_level(-1, 0);
    work->heading = rot.y;
    copy_vec4_a3(&work->emissionPosition.v, &work->poses[0].position.v);
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 15.0f;
    vec3_add_rotated_offset(&rot, &work->emissionPosition.v, &offset);
    copy_vec4_a3(&work->restorePosition.v, &work->poses[0].position.v);
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 24.0f;
    vec3_add_rotated_offset(&rot, &work->restorePosition.v, &offset);
    work->finished = 0;
    g_yuna_motion_seq_done = 1;
    g_caster_motion_seq_done = 1;
    g_cloak_motion_seq_done = 1;
}
