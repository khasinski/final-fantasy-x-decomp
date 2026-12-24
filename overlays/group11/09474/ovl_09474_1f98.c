#include "common.h"
#include "ovl_resident.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 *g_scene;
extern s32 g_yuna_motion_seq_done;
extern s32 g_caster_motion_seq_done;
extern s32 g_daigoro_motion_seq_done;
extern s32 g_gate_motion_seq_done;

extern void effect_target_get_pos(s32, float *, s32);
extern float effect_target_get_yaw(s32);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_target_set_visible_appear(s32, s32);
extern void effect_target_set_visible(s32, s32);

void yojimbo_summon_init_state(void) {
    float v0[4];
    float v1[4];
    int ofs;
    u8 *s;
    float *v1_p;

    s = g_scene;
    effect_target_get_pos(0, v0, 0);
    copy_vec(s + 0xCD0, v0);
    v1[0] = 0.0f;
    v1[1] = effect_target_get_yaw(0);
    {
        u8 *pc50 = s + 0xC50;
        v1[2] = 0.0f;
        v1_p = v1;
        v1[3] = 0.0f;
        copy_vec(pc50, v1_p);
    }
    copy_vec(s + 0xC60, v0);
    effect_target_set_org_mtx(0, s + 0xAD0);
    effect_target_make_scale_rot_mtx(0, s + 0xAD0, v1_p);
    copy_vec(s + 0xB00, s + 0xC60);

    copy_vec(s + 0xC70, v1_p);
    copy_vec(s + 0xC80, v0);
    ofs = 0xB10;
    effect_target_set_org_mtx(-1, s + ofs);
    effect_target_make_scale_rot_mtx(-1, s + ofs, v1_p);
    copy_vec(s + 0xB40, s + 0xC80);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    op_et_notice3_origin_off();

    *(s32 *)(s + 0xEDC) = 0;
    *(float *)(s + 0xEC8) = v1[1];
    *(float *)(s + 0xEC4) = 0.0f;
    {
        s32 one = 1;
        g_yuna_motion_seq_done = one;
        g_caster_motion_seq_done = one;
        g_daigoro_motion_seq_done = one;
        *(float *)(s + 0xEC0) = 0.0f;
        g_gate_motion_seq_done = one;
    }
}
