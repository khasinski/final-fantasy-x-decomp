#include "common.h"
#include "shared/battle/resident_api.h"
#include "shared/yojimbo_scene.h"
#include "shared/math/vector_ops.h"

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
    float pos[4];
    float rot[4];
    YojimboWork *w;
    float *rotation;

    w = g_scene;
    effect_target_get_pos(0, pos, 0);
    copy_vec(&w->origin, pos);
    rot[0] = 0.0f;
    rot[1] = effect_target_get_yaw(0);
    {
        P8Vec *yunaRotation = &w->yunaRotation;
        rot[2] = 0.0f;
        rotation = rot;
        rot[3] = 0.0f;
        copy_vec(yunaRotation, rotation);
    }
    copy_vec(&w->yunaPosition, pos);
    effect_target_set_org_mtx(0, &w->yunaMatrix);
    effect_target_make_scale_rot_mtx(0, &w->yunaMatrix, rotation);
    copy_vec(&w->yunaMatrix.r[3], &w->yunaPosition);

    copy_vec(&w->casterRotation, rotation);
    copy_vec(&w->casterPosition, pos);
    effect_target_set_org_mtx(-1, &w->casterMatrix);
    effect_target_make_scale_rot_mtx(-1, &w->casterMatrix, rotation);
    copy_vec(&w->casterMatrix.r[3], &w->casterPosition);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    op_et_notice3_origin_off();

    w->finished = 0;
    w->yaw = rot[1];
    w->yunaMdcTask = 0;
    {
        s32 one = 1;
        g_yuna_motion_seq_done = one;
        g_caster_motion_seq_done = one;
        g_daigoro_motion_seq_done = one;
        w->petalsTask = 0;
        g_gate_motion_seq_done = one;
    }
}
