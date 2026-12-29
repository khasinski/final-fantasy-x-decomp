#include "shared/math/vector_ops.h"
#include "group11/09474_yojimbo_summon/yojimbo_scene.h"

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
    YojimboWork *work = g_scene;
    P8Vec pos;
    P8Vec rot;

    effect_target_get_pos(0, &pos, 0);
    copy_vec(&work->origin, &pos);

    rot.f[0] = 0.0f;
    rot.f[1] = effect_target_get_yaw(0);
    rot.f[2] = 0.0f;
    rot.f[3] = 0.0f;
    copy_vec(&work->yunaRotation, &rot);
    copy_vec(&work->yunaPosition, &pos);
    effect_target_set_org_mtx(0, &work->yunaMatrix);
    effect_target_make_scale_rot_mtx(0, &work->yunaMatrix, &rot);
    copy_vec(&work->yunaMatrix.r[3], &work->yunaPosition);

    copy_vec(&work->casterRotation, &rot);
    copy_vec(&work->casterPosition, &pos);
    effect_target_set_org_mtx(-1, &work->casterMatrix);
    effect_target_make_scale_rot_mtx(-1, &work->casterMatrix, &rot);
    copy_vec(&work->casterMatrix.r[3], &work->casterPosition);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);

    work->yaw = rot.f[1];
    work->petalsTask = 0;
    work->yunaMdcTask = 0;
    work->finished = 0;
    g_caster_motion_seq_done = 1;
    g_gate_motion_seq_done = 1;
}
