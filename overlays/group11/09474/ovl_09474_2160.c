#include "common.h"

#include "ovl_resident.h"
extern u8 g_yuna_motion_seq[];
extern u8 g_caster_motion_seq[];
extern u8 g_particle_mgr[];

void *effect_target_get_handle(int target);
void effect_chr_dispose_with_mgrp(int model);
void effect_target_set_org_mtx(int target, int matrix);
void effect_motion_seq_end(void *seq, int motion);
void effect_target_set_visible(int target, int visible);
void effect_set_opponents_visible(int visible);
void effect_camera_free(void);
void particle_mgr_free_all(void *mgr);
void op_et_notice3_origin_on(void);

void yojimbo_summon_scene_cleanup(void)
{
    Ch_Dispose(effect_target_get_handle(2));
    effect_chr_dispose_with_mgrp(0x3016);
    effect_target_set_org_mtx(0, 0);
    effect_target_set_org_mtx(-1, 0);
    effect_target_set_org_mtx(1, 0);
    effect_motion_seq_end(g_yuna_motion_seq, 0);
    effect_motion_seq_end(g_caster_motion_seq, 0);
    effect_target_set_visible(0, 1);
    effect_set_opponents_visible(1);
    effect_target_set_visible(-1, 1);
    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
    effect_camera_free();
    particle_mgr_free_all(g_particle_mgr);
    op_et_notice3_origin_on();
}
