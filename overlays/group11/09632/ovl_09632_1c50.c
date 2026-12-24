#include "effect_camera.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xBE0];
    float vecBE0[4];
    u8 padBF0[0x218];
    float fE08;
} Ovl09632State_1c50;

extern u8 g_caster_motion_seq[];
extern Ovl09632State_1c50 *g_scene_work;

extern int MsSetChrVisibleAppear(int, int);

extern int effect_target_get_chr_id(int);
extern void effect_set_other_allies_visible(int);
extern void effect_set_opponents_visible(int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_chr_dispose_with_mgrp(int);
extern void effect_motion_seq_end(void *, int);
extern void particle_mgr_free_all(void *);
extern void effect_camera_init(int);
extern void effect_camera_free(void);
extern EffectCamera *effect_camera_get_slot(int);

void yojimbo_summon_camera_init(void)
{
    Ovl09632State_1c50 *s = g_scene_work;
    EffectCamera *m;

    effect_camera_init(0);
    m = effect_camera_get_slot(0);
    m->useTransform = 1;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixY(m, m, s->fE08);
    MMI_COPY_VEC_A3(m->transform.m[3], s->vecBE0);
}

void dark_yojimbo_summon_scene_cleanup(void)
{
    Ch_Dispose(effect_target_get_handle(1));
    effect_chr_dispose_with_mgrp(0x3016);
    effect_target_set_org_mtx(-1, 0);
    effect_motion_seq_end(g_caster_motion_seq, 0);
    effect_set_other_allies_visible(1);
    effect_set_opponents_visible(1);
    effect_target_set_visible(-1, 1);
    MsSetChrVisibleAppear(effect_target_get_chr_id(-1) + 1, 1);
    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
    effect_camera_free();
    particle_mgr_free_all(g_particle_mgr);
}
