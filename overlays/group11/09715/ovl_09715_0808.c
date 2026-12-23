#include "effect_script.h"
#include "p8_particle_setup.h"
/* 09715/09757 init, script task, and flag setter (276 B span / 272 B code, 3 funcs). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern EffectScriptWord g_ovl_dat_0310[];
extern EffectScript g_ovl_script;
extern int g_ovl_arg0;
extern int g_ovl_w6a14;
extern int g_ovl_w6a18;
extern void *g_ovl_ptr_6b90;
extern void *g_ovl_ptr_6b94;
extern P8PppMgr g_ovl_mgr;

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern int effect_script_run(EffectScript *);
extern void MsEffectTerminate(int);
void screen_overlay_script_task(P8Task *);

int screen_overlay_effect_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8Task *task;

    g_ovl_ptr_6b94 = p + 0x40000;
    g_ovl_ptr_6b90 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_6b90, 0x40000);
    g_ovl_w6a14 = -1;
    g_ovl_w6a18 = 0;
    effect_script_start(&g_ovl_script, g_ovl_dat_0310);
    task = effect_task_alloc(screen_overlay_script_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}

void screen_overlay_script_task(P8Task *task)
{
    if (effect_script_run(&g_ovl_script) == 1) {
        MsEffectTerminate(g_ovl_arg0);
    }
}

int screen_overlay_request_end(void)
{
    g_ovl_w6a18 = 1;
    return 0;
}
