#include "shared/math/vector_ops.h"
#include "group11/09474_yojimbo_summon/yojimbo_scene.h"

extern void effect_target_set_hide_effect(int, int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);

void yojimbo_summon_short_gate_show_raised(void)
{
    YojimboWork *work = g_scene;
    P8Mtx *matrix = &work->gateMatrix;
    P8Vec *rotation;

    effect_target_set_org_mtx(2, matrix);
    rotation = &work->gateRotation;
    copy_vec(rotation, &work->casterRotation);
    copy_vec(&work->gatePosition, &work->casterPosition);
    effect_target_make_scale_rot_mtx(2, matrix, rotation);
    work->gatePosition.f[1] -= 5.0f;
    effect_target_set_hide_effect(2, 0);
}
