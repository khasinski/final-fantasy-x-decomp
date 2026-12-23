#include "effect_camera.h"
#include "three_pass_mesh_state.h"

#include "vector_ops.h"
#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x04];
    int w04;
    u8 pad08[0x0D];
    u8 b15;
    u8 b16;
    u8 pad17[0xAD];
    void *pC4;
    void *pC8;
} StateB48_09630_3890;

extern StateB48_09630_3890 g_targets;
extern P8PppMgr g_particle_mgr;
extern u8 g_caster_motion_seq[];
extern MeshEffect09630 *g_scene_work;


extern void shiva_summon_capture_prop_mdc(void);
extern void *effect_target_get_handle(int);
extern void effect_target_set_effect_level(int, int);
extern void effect_target_set_visible(int, int);
extern void effect_set_other_allies_visible(int);
extern void effect_set_opponents_visible(int);
extern void effect_target_set_calc_norm(int, int);
extern void effect_target_set_org_mtx(int, int);
extern void effect_chr_load_start(int);
extern void *effect_chr_alloc_with_mgrp(int);
extern void effect_chr_dispose_with_mgrp(int);
extern void effect_motion_seq_end(void *, int);
extern void particle_mgr_free_all(void *);
extern void effect_camera_init(int);
extern void effect_camera_free(void);
extern EffectCamera *effect_camera_get_slot(int);
extern void effect_screen_blur_start(BlurTrack *, int);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);

void shiva_summon_camera_init(void)
{
    MeshEffect09630 *w = g_scene_work;
    EffectCamera *o;

    effect_camera_init(0);
    o = effect_camera_get_slot(0);
    o->useTransform = 1;
    sceVu0UnitMatrix(o);
    sceVu0RotMatrixY(o, o, w->heading);
    copy_vec(&o->transform.m[3], &w->poses[0].position);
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
    StateB48_09630_3890 *s = &g_targets;
    void *h;

    h = effect_chr_alloc_with_mgrp(0x3011);
    s->pC4 = h;
    s->b15 = 0x20;
    Ch_EnClip(h, 0);

    h = effect_chr_alloc_with_mgrp(0x3013);
    s->pC8 = h;
    s->b16 = 0x21;
    Ch_EnClip(h, 0);

    s->w04 = 3;
    shiva_summon_capture_prop_mdc();
}

void shiva_summon_fade_blur_in(void)
{
    MeshEffect09630 *w = g_scene_work;
    BlurTrack *p;

    effect_screen_fade_gray_start(&w->fades[0], 0x1E, 0, 1.0f, 0.5f);
    p = &w->blur;
    p->start = 0x64;
    p->onFinish = 0;
    p->end = 0;
    p->delay = 0;
    effect_screen_blur_start(p, 0x96);
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x8000);
}
