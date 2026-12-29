#include "shared/camera/effect_camera.h"
#include "group11/09206_shiva_summon/three_pass_mesh_state.h"

#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "shared/target/effect_target_table.h"
extern EffectTargetTable g_targets;
extern P8PppMgr g_particle_mgr;
extern u8 g_caster_motion_seq[];
extern MeshEffect09630 *g_scene_work;


extern void shiva_summon_capture_prop_mdc(void);
extern void *effect_target_get_handle(int);
extern void effect_target_set_effect_level(int, int);
extern void effect_target_set_visible(int, int);
extern void effect_set_other_allies_visible(int);
extern void effect_set_opponents_visible(int);
extern int effect_target_set_calc_norm(int, int);
extern void effect_target_set_org_mtx(int, int);
extern void effect_chr_load_start(int);
extern void *effect_chr_alloc_with_mgrp(int);
extern void effect_chr_dispose_with_mgrp(int);
extern void effect_motion_seq_end(void *, int);
extern int particle_mgr_free_all(void *);
extern void effect_camera_init(int);
extern void effect_camera_free(void);
extern EffectCamera *effect_camera_get_slot(int);
extern void effect_screen_blur_start(BlurTrack *, int);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);

void shiva_summon_camera_init(void)
{
    MeshEffect09630 *work = g_scene_work;
    EffectCamera *camera;

    effect_camera_init(0);
    camera = effect_camera_get_slot(0);
    camera->useTransform = 1;
    sceVu0UnitMatrix(camera);
    sceVu0RotMatrixY(camera, camera, work->heading);
    copy_vec(&camera->transform.m[3], &work->poses[0].position);
}

void dark_shiva_summon_scene_cleanup(void)
{
    Ch_Dispose(effect_target_get_handle(1));
    Ch_Dispose(effect_target_get_handle(2));
    effect_chr_dispose_with_mgrp(0x3011);
    effect_chr_dispose_with_mgrp(0x3013);
    effect_target_set_org_mtx(-1, 0);
    effect_motion_seq_end(g_caster_motion_seq, 0);
    effect_target_set_visible(-1, 1);
    effect_target_set_calc_norm(-1, 0);
    effect_target_set_effect_level(-1, 1);
    effect_set_other_allies_visible(1);
    effect_set_opponents_visible(1);
    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
    Sg_Blur(0);
    particle_mgr_free_all(&g_particle_mgr);
    effect_camera_free();
    MsEffectCameraEnd(0);
}

void shiva_summon_load_props(void)
{
    effect_chr_load_start(0x3011);
    effect_chr_load_start(0x3013);
}

void shiva_summon_alloc_props(void)
{
    EffectTargetTable *targets = &g_targets;
    void *chr;

    chr = effect_chr_alloc_with_mgrp(0x3011);
    targets->handles[0x20] = (uptr)chr;
    targets->ids[1] = 0x20;
    Ch_EnClip(chr, 0);

    chr = effect_chr_alloc_with_mgrp(0x3013);
    targets->handles[0x21] = (uptr)chr;
    targets->ids[2] = 0x21;
    Ch_EnClip(chr, 0);

    targets->count = 3;
    shiva_summon_capture_prop_mdc();
}

void shiva_summon_fade_blur_in(void)
{
    MeshEffect09630 *work = g_scene_work;
    BlurTrack *blur;

    effect_screen_fade_gray_start(&work->fades[0], 1.0f, 0.5f, 0x1E, 0);
    blur = &work->blur;
    blur->start = 0x64;
    blur->onFinish = 0;
    blur->end = 0;
    blur->delay = 0;
    effect_screen_blur_start(blur, 0x96);
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x8000);
}
