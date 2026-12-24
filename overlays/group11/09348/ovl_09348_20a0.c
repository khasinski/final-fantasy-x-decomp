#include "particle_part_scene.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

static inline void copy_vec_v1(void *dst, void *src) {
    void *d = dst;
    MMI_COPY_VEC_A3(d, src);
}

extern PartScene9348 *g_scene_work;
extern s32 g_caster_motion_seq_done;
extern s32 g_yuna_motion_seq_done;

void effect_target_get_pos(s32, float *, s32);
float effect_target_get_yaw(s32);
void effect_target_set_org_mtx(s32, void *);
void effect_target_make_scale_rot_mtx(s32, void *, void *);
void effect_target_set_visible_appear(s32, s32);
void effect_target_set_visible(s32, s32);
void vec3_add_rotated_offset(void *, void *, void *);

void ifrit_summon_work_init(void) {
    float v0[4];
    float v1[4];
    float v2[4];
    PartScene9348 *s1 = g_scene_work;

    effect_target_get_pos(0, v0, 0);
    copy_vec(s1->vec1570, v0);
    v1[0] = 0.0f;
    v1[1] = effect_target_get_yaw(0);
    {
        void *p = s1->vec1530;
        v1[2] = 0.0f;
        copy_vec(p, v1);
    }
    copy_vec(s1->vec1540, v0);
    effect_target_set_org_mtx(0, s1->buf14B0);
    effect_target_make_scale_rot_mtx(0, s1->buf14B0, v1);
    copy_vec(s1->vec14E0, s1->vec1540);
    copy_vec_v1(s1->vec1550, v1);
    copy_vec(s1->vec1560, v0);
    s1->vec1560[1] += 47.0f;
    {
        u8 *b14f0;
        b14f0 = s1->buf14F0;
        effect_target_set_org_mtx(-1, b14f0);
        effect_target_make_scale_rot_mtx(-1, b14f0, v1);
    }
    copy_vec(s1->vec1520, s1->vec1560);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    s1->f1840 = v1[1];
    copy_vec(s1->vec1580, s1->vec1540);
    v2[0] = 0.0f;
    v2[1] = 0.0f;
    v2[2] = -5.0f;
    vec3_add_rotated_offset(v1, s1->vec1580, v2);
    s1->finished = 0;
    g_yuna_motion_seq_done = 1;
    g_caster_motion_seq_done = 1;
}
