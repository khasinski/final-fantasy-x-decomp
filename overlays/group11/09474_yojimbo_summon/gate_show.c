#include "common.h"
#include "shared/yojimbo_scene.h"
#include "shared/math/vector_ops.h"

extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_target_set_hide_effect(s32, s32);

void yojimbo_summon_gate_show(void) {
    YojimboWork *w = g_scene;
    P8Mtx *matrix = &w->gateMatrix;

    effect_target_set_org_mtx(2, matrix);
    copy_vec(&w->gateRotation, &w->casterRotation);
    copy_vec(&w->gatePosition, &w->casterPosition);
    effect_target_make_scale_rot_mtx(2, matrix, &w->gateRotation);
    effect_target_set_hide_effect(2, 0);
}
