#include "effect_script.h"
#include "p8_particle_setup.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern u8 g_targets[];
extern u8 g_particle_mgr[];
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
extern void animated_particle_pool_init(void *, s32);
extern void yojimbo_summon_particle_task(P8Task *);

extern void yojimbo_summon_script_task(P8Task *);

s32 yojimbo_summon_scene_start(void) {
    u8 *base = g_work_mem;
    P8PppMgr *t;
    P8Task *task;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    {
        u8 *p18 = base + 0x180000;
        u8 *p1d = base + 0x1D1400;
        g_yuna_mdc = p18;
        g_scene = p1d;
    }

    g_targets[0x15] = 0x1E;
    *(void **)(g_targets + 0xBC) = MsGetChrHandle(0x1E);
    *(s32 *)(g_targets + 0x4) = 2;

    t = (P8PppMgr *)g_particle_mgr;
    t->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(t, g_particle_prop_ops, base, 0x40000);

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
