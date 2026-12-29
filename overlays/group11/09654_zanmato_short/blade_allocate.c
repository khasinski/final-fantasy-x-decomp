#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/target/effect_target_table.h"
#include "group11/09478_zanmato/slice_api.h"

extern PairedScene *g_scene;
extern EffectTargetTable g_targets;

extern void *effect_chr_alloc_with_mgrp(int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void effect_target_set_hide_effect(int, int);

void zanmato_short_alloc_blade_prop(void)
{
    PairedScene *scene = g_scene;
    EffectTargetTable *targets = &g_targets;
    void *blade;

    blade = effect_chr_alloc_with_mgrp(0x3018);
    targets->ids[0] = 0x20;
    targets->handles[0x20] = (uptr)blade;
    Ch_EnClip(blade, 0);
    effect_target_set_org_mtx(0, &scene->transforms[1]);
    MMI_COPY_VEC_A3(&scene->poses[1].rotation, &scene->poses[0].rotation);
    MMI_COPY_VEC_A3(&scene->poses[1].position, &scene->poses[0].position);
    effect_target_make_scale_rot_mtx(0, &scene->transforms[1], &scene->poses[1].rotation);
    effect_target_set_hide_effect(0, 1);
}

void zanmato_short_fade_in(void)
{
    PairedScene *scene = g_scene;

    Sg_SetFocus(0, 0x8000);
    Sg_SetFocus(1, 0x10000);
    effect_screen_fade_gray_start(&scene->effects.screen.fades[0], 1.0f, 0.5f, 0x14, 0);
}
