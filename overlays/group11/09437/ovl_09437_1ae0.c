#include "p8_particle_setup.h"
#include "effect_script.h"
#include "common.h"

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern P8PppMgr g_particle_mgr;
extern s32 g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern u8 *g_scene_work;
extern u8 *g_framebuffer_save_buf;
extern u8 *g_shape_packet_buf;
extern u8 g_effect_oef2_data[];

extern void blitz_ace_script_task(P8Task *);
extern void blitz_ace_particle_task(P8Task *);
extern void blitz_ace_init_state(void);
extern void effect_set_map_color_mod(s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void animated_particle_pool_init(void *, s32);
extern void particle_obj_pool_init(void *, s32);

s32 blitz_ace_scene_start(void)
{
    u8 *s1 = g_work_mem;
    P8PppMgr *s0;
    P8Task *task;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = s1 + 0x040000;
    g_shape_packet_buf = s1 + 0x140000;
    g_framebuffer_save_buf = s1 + 0x180000;
    g_scene_work = s1 + 0x1F5000;
    s0 = &g_particle_mgr;
    s0->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(s0, g_particle_prop_ops, s1, 0x40000);
    blitz_ace_init_state();
    particle_obj_pool_init(s1 + 0x1F0000, 0x40);
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);
    task = effect_task_alloc(blitz_ace_script_task);
    task->group = 1;
    effect_task_enqueue(task);
    animated_particle_pool_init(s1 + 0x1E8000, 0x100);
    task = effect_task_alloc(blitz_ace_particle_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}
