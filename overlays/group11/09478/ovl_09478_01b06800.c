#include "vu0.h"
#include "common.h"
#include "ovl_resident.h"
#include "effect_target_table.h"
#include "paired_scene.h"
#include "externs.h"

extern Scene9478 *g_scene;

extern EffectTargetTable g_targets;

extern void *effect_chr_alloc_with_mgrp(int);
extern void effect_target_set_org_mtx(int, void *);
extern void zanmato_capture_blade_mdc(void);
extern void effect_target_set_hide_effect(int, int);

void zanmato_alloc_blade_prop(void)
{
    Scene9478 *w = g_scene;
    EffectTargetTable *targets = &g_targets;
    float (*matrix)[4] = w->scene.transforms[1].m;
    void *r;

    r = effect_chr_alloc_with_mgrp(0x3018);
    targets->ids[0] = 0x20;
    targets->handles[0x20] = (uptr)r;
    Ch_EnClip(r, 0);
    effect_target_set_org_mtx(0, matrix);
    MMI_COPY_VEC_A3(&w->scene.poses[1].rotation, &w->scene.poses[0].rotation);
    MMI_COPY_VEC_A3(&w->scene.poses[1].position, &w->scene.poses[0].position);
    effect_target_make_scale_rot_mtx(0, matrix, &w->scene.poses[1].rotation);
    zanmato_capture_blade_mdc();
    effect_target_set_hide_effect(0, 1);
}
