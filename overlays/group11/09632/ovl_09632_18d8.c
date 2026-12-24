#include "effect_script.h"
#include "ffx/oef2.h"
#include "p8_types.h"

extern u8 g_work_mem[];
extern Oef2Hdr g_effect_oef2_data;
extern u8 g_particle_prop_ops[];
extern EffectScript g_scene_script;
extern EffectScriptWord g_scene_script_code[];
extern EffectScript g_camera_script;
extern EffectScriptWord g_camera_script_code[];
extern void dark_yojimbo_summon_script_task(P8Task *);
extern void yojimbo_summon_particle_task(P8Task *);
extern P8PppMgr g_particle_mgr;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern void *g_scene_work;
extern void *g_shape_packet_buf;
extern s32 g_warp_grid_hook_id;

extern void particle_mgr_init(void *, void *, void *, int);
extern void dark_yojimbo_summon_init_state(void);
extern void yojimbo_summon_camera_init(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(int);
extern void particle_obj_pool_init(void *, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void animated_particle_pool_init(void *, int);

int dark_yojimbo_summon_scene_start(void) {
    u8 *p = g_work_mem;
    P8PppMgr *env = &g_particle_mgr;
    P8Task *t;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = p + 0x40000;
    g_shape_packet_buf = p + 0x140000;
    g_scene_work = p + 0x1D1400;
    env->cfg = op_oef2_a_get(&g_effect_oef2_data, 8, 0);
    particle_mgr_init(env, g_particle_prop_ops, p, 0x40000);
    dark_yojimbo_summon_init_state();
    yojimbo_summon_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);
    g_warp_grid_hook_id = -1;
    particle_obj_pool_init(p + 0x1D0000, 16);
    t = effect_task_alloc(dark_yojimbo_summon_script_task);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(p + 0x1B0000, 1024);
    t = effect_task_alloc(yojimbo_summon_particle_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
