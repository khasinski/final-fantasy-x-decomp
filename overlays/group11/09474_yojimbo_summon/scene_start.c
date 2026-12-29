/* Effect 09474: the scene in which Yojimbo appears. This file starts two effect scripts, one for the scene and one
 * for cameras and sounds. First particles start at the weapon of the first target and a warp grid covers the screen;
 * then the scene shows battle character 0x1E, which belongs to Yojimbo, a loaded prop model, and at last the caster,
 * hidden until then. The other files are the steps that the scene script calls. */
#include "shared/script/effect_script.h"
#include "shared/particle/particle_config.h"
#include "shared/battle/resident_api.h"
#include "shared/yojimbo_scene.h"
#include "effect_runtime.h"

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern P8Targets g_targets;
extern s32 g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern u8 *g_yuna_mdc;
extern s32 g_warp_grid_hook_id;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern void particle_mgr_init(void *, void *, void *, s32);
extern void yojimbo_summon_capture_yuna_mdc(void);
extern void yojimbo_summon_init_state(void);
extern void yojimbo_summon_camera_init(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(s32);
extern void particle_obj_pool_init(void *, s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(void *);
extern void *animated_particle_pool_init(void *, s32);
extern void yojimbo_summon_particle_task(P8Task *);

extern void yojimbo_summon_script_task(P8Task *);

s32 yojimbo_summon_scene_start(void) {
    u8 *base = g_work_mem;
    P8PppMgr *mgr;
    P8Task *task;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    {
        u8 *mdcBuffer = base + 0x180000;
        YojimboWork *work = (YojimboWork *)(base + 0x1D1400);
        g_yuna_mdc = mdcBuffer;
        g_scene = work;
    }

    g_targets.ids[1] = 0x1E;
    g_targets.handles[0x1E] = (sptr)MsGetChrHandle(0x1E);
    g_targets.count = 2;

    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, base, 0x40000);

    yojimbo_summon_capture_yuna_mdc();
    yojimbo_summon_init_state();
    yojimbo_summon_camera_init();

    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);

    g_warp_grid_hook_id = -1;
    particle_obj_pool_init(base + 0x1D0000, 0x10);

    task = effect_task_alloc(yojimbo_summon_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    animated_particle_pool_init(base + 0x1B0000, 0x400);

    task = effect_task_alloc(yojimbo_summon_particle_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}
