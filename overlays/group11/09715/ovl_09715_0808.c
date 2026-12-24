#include "effect_script.h"
#include "p8_particle_setup.h"
/* 09715/09757 init, script task, and flag setter (276 B span / 272 B code, 3 funcs). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScript g_scene_script;
extern int g_ovl_arg0;
extern int g_white_flash_draw_hook_id;
extern int g_end_requested;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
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

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    g_white_flash_draw_hook_id = -1;
    g_end_requested = 0;
    effect_script_start(&g_scene_script, g_scene_script_code);
    task = effect_task_alloc(screen_overlay_script_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}

void screen_overlay_script_task(P8Task *task)
{
    if (effect_script_run(&g_scene_script) == 1) {
        MsEffectTerminate(g_ovl_arg0);
    }
}

int screen_overlay_request_end(void)
{
    g_end_requested = 1;
    return 0;
}
