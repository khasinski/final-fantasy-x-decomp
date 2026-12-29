#include "common.h"

#include "shared/battle/resident_api.h"
#include "target_api.h"
extern u8 g_yuna_motion_seq[];
extern u8 g_caster_motion_seq[];

extern void *effect_target_get_handle(int);
extern void effect_set_opponents_visible(int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_chr_dispose_with_mgrp(int);
extern void effect_motion_seq_end(void *, int);
extern void effect_camera_free(void);

void shiva_summon_short_scene_cleanup(void)
{
    struct Chr *p;

    Ch_Dispose(effect_target_get_handle(1));
    effect_chr_dispose_with_mgrp(0x3013);
    effect_target_set_org_mtx(0, 0);
    effect_target_set_org_mtx(-1, 0);
    effect_motion_seq_end(g_yuna_motion_seq, 0);
    effect_motion_seq_end(g_caster_motion_seq, 0);
    effect_target_set_visible(0, 1);
    effect_target_set_visible(-1, 1);
    effect_target_set_calc_norm(-1, 0);
    effect_target_set_effect_level(-1, 1);
    effect_set_opponents_visible(1);
    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
    Sg_Blur(0);
    p = effect_target_get_weapon_handle(0, 1);
    if (p != 0) {
        Ch_SetHideEffect(p, 0);
    }
    effect_camera_free();
}

int shiva_summon_short_scene_cleanup_cb(void)
{
    shiva_summon_short_scene_cleanup();
    return 0;
}
