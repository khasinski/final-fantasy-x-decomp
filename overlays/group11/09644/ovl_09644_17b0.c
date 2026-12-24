#include "vector_ops.h"
#include "yojimbo_scene.h"

extern void effect_target_set_hide_effect(int, int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);

void yojimbo_summon_short_gate_show_raised(void)
{
    YojimboWork *w = g_scene;
    P8Mtx *matrix = &w->gateMatrix;
    P8Vec *rotation;

    effect_target_set_org_mtx(2, matrix);
    rotation = &w->gateRotation;
    copy_vec(rotation, &w->casterRotation);
    copy_vec(&w->gatePosition, &w->casterPosition);
    effect_target_make_scale_rot_mtx(2, matrix, rotation);
    w->gatePosition.f[1] -= 5.0f;
    effect_target_set_hide_effect(2, 0);
}
