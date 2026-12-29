#include "shared/script/effect_script.h"
#include "scene_work.h"
#include "shared/particle/particle_config.h"

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern P8PppMgr g_particle_mgr;
extern int g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern Scene9642 *g_scene_work;
extern u8 *g_shape_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern void shiva_summon_short_script_task(P8Task *task);
extern void shiva_summon_particle_task(P8Task *task);
extern void shiva_summon_short_init_state(void);
extern void shiva_summon_camera_init(void);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void *animated_particle_pool_init(void *, int);

int shiva_summon_short_scene_start(void)
{
    u8 *mem = g_work_mem;
    P8PppMgr *mgr = &g_particle_mgr;
    P8Task *task;

    g_ppp_packet_buf = mem + 0x40000;
    g_particle_heap_buf = 0;
    g_shape_packet_buf = mem + 0x120000;
    g_scene_work = (Scene9642 *)(mem + 0x180000);
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, mem, 0x40000);
    shiva_summon_short_init_state();
    shiva_summon_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);
    task = effect_task_alloc(shiva_summon_short_script_task);
    task->group = 1;
    effect_task_enqueue(task);
    animated_particle_pool_init(mem + 0x160000, 0x400);
    task = effect_task_alloc(shiva_summon_particle_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}
