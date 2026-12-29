#include "shared/camera/effect_camera.h"
#include "common.h"

#include "shared/battle/resident_api.h"
#include "packet_state.h"
#include "scene_work.h"
#include "vu0.h"

extern u8 g_caster_motion_seq[];

extern int MsSetChrVisibleAppear(int, int);

extern int effect_target_get_chr_id(int);
extern void effect_set_other_allies_visible(int);
extern void effect_set_opponents_visible(int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_chr_dispose_with_mgrp(int);
extern void effect_motion_seq_end(void *, int);
extern int particle_mgr_free_all(void *);
extern void effect_camera_init(int);
extern void effect_camera_free(void);
extern EffectCamera *effect_camera_get_slot(int);

void yojimbo_summon_camera_init(void)
{
    YojimboScene *scene = g_scene_work;
    EffectCamera *camera;

    effect_camera_init(0);
    camera = effect_camera_get_slot(0);
    camera->useTransform = 1;
    sceVu0UnitMatrix(camera);
    sceVu0RotMatrixY(camera, camera, scene->yaw);
    MMI_COPY_VEC_A3(camera->transform.m[3], scene->casterPosition);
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
