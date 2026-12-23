#include "common.h"

#include "ovl_resident.h"
extern u8 D_01B0A400[];
extern u8 D_01B0A420[];
extern u8 D_01B0A2F8[];

void *effect_target_get_handle(int a0);
void effect_chr_dispose_with_mgrp(int a0);
void effect_target_set_org_mtx(int a0, int a1);
void effect_motion_seq_end(void *a0, int a1);
void effect_target_set_visible(int a0, int a1);
void effect_set_opponents_visible(int a0);
void effect_camera_free(void);
void particle_mgr_free_all(void *a0);
void func_0029A890(void);

void yojimbo_summon_scene_cleanup(void)
{
    Ch_Dispose(effect_target_get_handle(2));
    effect_chr_dispose_with_mgrp(0x3016);
    effect_target_set_org_mtx(0, 0);
    effect_target_set_org_mtx(-1, 0);
    effect_target_set_org_mtx(1, 0);
    effect_motion_seq_end(D_01B0A400, 0);
    effect_motion_seq_end(D_01B0A420, 0);
    effect_target_set_visible(0, 1);
    effect_set_opponents_visible(1);
    effect_target_set_visible(-1, 1);
    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
    effect_camera_free();
    particle_mgr_free_all(D_01B0A2F8);
    func_0029A890();
}
