#include "effect_script.h"
#include "p8_particle_setup.h"
/* 09427 effect initializer (176 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern EffectScriptWord g_ovl_dat_04c8[];
extern EffectScript g_ovl_script;
extern void *g_ovl_ptr_6a40;
extern void *g_ovl_ptr_6a44;
extern P8PppMgr g_ovl_mgr;

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_script_particles_poll(P8Task *);

int ice_crack_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8Task *task;

    g_ovl_ptr_6a44 = p + 0x40000;
    g_ovl_ptr_6a40 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_6a40, 0x40000);
    effect_script_start(&g_ovl_script, g_ovl_dat_04c8);
    task = effect_task_alloc(effect_script_particles_poll);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}
