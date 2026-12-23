#include "p8_particle_setup.h"
/* 09413 init (200 B). */

#include "effect_script.h"
#include "common.h"

extern u32 g_ovl_6750;
extern u8 *g_ovl_ptr_6930;
extern u8 *g_ovl_ptr_6934;
extern s32 g_ovl_3d0[2];
extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern EffectScriptWord g_ovl_dat_0388[];
extern EffectScript g_ovl_6890;
extern P8PppMgr g_ovl_mgr;

extern void effect_targets_init_field(u32);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern s32 effect_task_alloc(void *);
extern void effect_task_enqueue(s32);
extern void effect_script_particles_poll(void);

s32 field_aura_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;

    g_ovl_ptr_6930 = p;
    g_ovl_ptr_6934 = p + 0x40000;
    g_ovl_3d0[0] = 0x14;
    g_ovl_3d0[1] = 0;
    effect_targets_init_field(g_ovl_6750);
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_6930, 0x40000);
    effect_script_start(&g_ovl_6890, g_ovl_dat_0388);
    effect_task_enqueue(effect_task_alloc((void *)effect_script_particles_poll));
    return 0;
}
