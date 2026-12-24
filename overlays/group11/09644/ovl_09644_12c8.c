#include "vector_ops.h"
#include "yojimbo_scene.h"

extern s32 g_caster_motion_seq_done;
extern s32 g_gate_motion_seq_done;

extern void effect_target_get_pos(int, P8Vec *, int);
extern float effect_target_get_yaw(int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_target_make_scale_rot_mtx(int, void *, P8Vec *);
extern void effect_target_set_visible_appear(int, int);
extern void effect_target_set_visible(int, int);

void yojimbo_summon_short_init_state(void)
{
    YojimboWork *w = g_scene;
    P8Vec pos;
    P8Vec rot;

    effect_target_get_pos(0, &pos, 0);
    copy_vec(&w->origin, &pos);

    rot.f[0] = 0.0f;
    rot.f[1] = effect_target_get_yaw(0);
    rot.f[2] = 0.0f;
    rot.f[3] = 0.0f;
    copy_vec(&w->yunaRotation, &rot);
    copy_vec(&w->yunaPosition, &pos);
    effect_target_set_org_mtx(0, &w->yunaMatrix);
    effect_target_make_scale_rot_mtx(0, &w->yunaMatrix, &rot);
    copy_vec(&w->yunaMatrix.r[3], &w->yunaPosition);

    copy_vec(&w->casterRotation, &rot);
    copy_vec(&w->casterPosition, &pos);
    effect_target_set_org_mtx(-1, &w->casterMatrix);
    effect_target_make_scale_rot_mtx(-1, &w->casterMatrix, &rot);
    copy_vec(&w->casterMatrix.r[3], &w->casterPosition);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);

    w->yaw = rot.f[1];
    w->petalsTask = 0;
    w->yunaMdcTask = 0;
    w->finished = 0;
    g_caster_motion_seq_done = 1;
    g_gate_motion_seq_done = 1;
}
