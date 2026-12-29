#include "shared/motion/motion_sequence.h"
#include "shared/battle/resident_api.h"
#include "shared/camera/camera_track.h"
extern P8Motion g_yuna_motion_seq;
extern P8Motion g_shiva_motion_seq;


void shiva_summon_scene_cleanup(void)
{
    struct Chr *v;

    Ch_Dispose(effect_target_get_handle(1));
    Ch_Dispose(effect_target_get_handle(2));
    effect_chr_dispose_with_mgrp(0x3011);
    effect_chr_dispose_with_mgrp(0x3013);
    effect_target_set_org_mtx(0, 0);
    effect_target_set_org_mtx(-1, 0);
    effect_motion_seq_end(&g_yuna_motion_seq, 0);
    effect_motion_seq_end(&g_shiva_motion_seq, 0);
    effect_target_set_visible(0, 1);
    effect_target_set_visible(-1, 1);
    effect_target_set_calc_norm(-1, 0);
    effect_target_set_effect_level(-1, 1);
    effect_set_opponents_visible(1);
    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
    Sg_Blur(0);
    v = effect_target_get_weapon_handle(0, 1);
    if (v != 0) {
        Ch_SetHideEffect(v, 0);
    }
    effect_camera_free();
}
