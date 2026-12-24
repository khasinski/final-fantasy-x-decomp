#include "particle_part_scene.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern PartScene9612 *g_scene_work;
extern s32 g_caster_motion_seq_done;

extern void effect_target_get_pos(s32, float *, s32);
extern float effect_target_get_yaw(s32);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_target_set_visible_appear(s32, s32);
extern void effect_target_set_visible(s32, s32);
extern void vec3_add_rotated_offset(void *, void *, void *);

void dark_ifrit_summon_work_init(void) {
    float v0[4];
    float v1[4];
    float v2[4];
    PartScene9612 *s;
    float *v1_p;

    s = g_scene_work;
    effect_target_get_pos(-1, v0, 0);
    copy_vec(s->vec1510, v0);
    v1[0] = 0.0f;
    v1[1] = effect_target_get_yaw(-1);
    {
        float *p14f0 = s->vec14F0;
        v1[2] = 0.0f;
        v1_p = v1;
        copy_vec(p14f0, v1_p);
    }
    copy_vec(s->vec1500, v0);
    effect_target_set_org_mtx(-1, s->buf14B0);
    effect_target_make_scale_rot_mtx(-1, s->buf14B0, v1_p);
    copy_vec(s->vec14E0, s->vec1500);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);

    s->f1800 = v1[1];
    copy_vec(s->vec1520, v0);
    v2[0] = 0.0f;
    v2[1] = 0.0f;
    v2[2] = -5.0f;
    vec3_add_rotated_offset(v1_p, s->vec1520, v2);
    s->finished = 0;
    g_caster_motion_seq_done = 1;
}
