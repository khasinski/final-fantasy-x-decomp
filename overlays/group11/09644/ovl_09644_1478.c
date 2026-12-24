#include "common.h"

#include "ovl_resident.h"
#include "yojimbo_scene.h"
#include "externs.h"
extern u8 g_caster_motion_seq[];

extern void effect_set_opponents_visible(int);
extern void effect_target_set_org_mtx(int, int);
extern void effect_chr_dispose_with_mgrp(int);
extern void effect_motion_seq_end(void *, int);
extern void particle_mgr_free_all(void *);
extern void effect_camera_free(void);

void yojimbo_summon_short_scene_cleanup(void)
{
    Ch_Dispose(effect_target_get_handle(2));
    effect_chr_dispose_with_mgrp(0x3016);
    effect_target_set_org_mtx(0, 0);
    effect_target_set_org_mtx(-1, 0);
    effect_target_set_org_mtx(1, 0);
    effect_motion_seq_end(g_caster_motion_seq, 0);
    effect_target_set_visible(0, 1);
    effect_set_opponents_visible(1);
    effect_target_set_visible(-1, 1);
    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
    effect_camera_free();
    particle_mgr_free_all(&g_particle_mgr);
}
