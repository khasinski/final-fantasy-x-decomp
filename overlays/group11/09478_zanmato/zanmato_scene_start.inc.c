/* Memory, tasks and scripts of Yojimbo's Zanmato (09478, short form 09654). The includer defines ZanmatoScene
 * and ZANMATO_SCENE_START; BLADE_MDC where the scene draws the blade from a copy. */
#include "shared/particle/particle_config.h"
#include "shared/script/effect_script.h"
#include "common.h"
#include "shared/target/effect_target_table.h"
#include "shared/battle/attack/paired_scene.h"

extern EffectTargetTable g_targets;
extern u8 g_buf_base[];
extern u8 *g_ppp_packet_buf;
extern s32 g_particle_heap_buf;
extern u8 *g_shape_packet_buf;
extern u8 *g_slice_vertex_buf;
extern u8 *g_slice_tri_buf;
extern ZanmatoScene *g_scene;
extern P8PppMgr g_particle_mgr;
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern EffectScript g_scene_event_script;   /* g_scene_script in the other files: with that name the compiler takes other registers */
extern EffectScriptWord g_scene_script_code[];
extern EffectScript g_camera_script;
extern EffectScriptWord g_camera_script_code[];
extern void zanmato_script_task(P8Task *);
extern void zanmato_particle_task(P8Task *);

extern void particle_mgr_init(void *mgr, void *data, void *buf, s32 size);
extern void zanmato_init_state(void);
extern void particle_obj_pool_init(void *pool, s32 count);
extern void zanmato_camera_init(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(s32 on);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void *animated_particle_pool_init(void *buf, s32 count);

s32 ZANMATO_SCENE_START(void)
{
    s32 i;
    P8Task *task;
    u8 *base = g_buf_base;
    EffectTargetTable *targets = &g_targets;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x130000;
    g_slice_vertex_buf = base + 0x150000;
    g_slice_tri_buf = base + 0x190000;
#ifdef BLADE_MDC
    BLADE_MDC = base + 0x210000;
#endif
    g_scene = (ZanmatoScene *)(base + 0x22FD00);

    for (i = targets->count - 1; i >= 0; i--) {
        targets->ids[i + 1] = targets->ids[i];
    }
    targets->count++;

    {
        P8PppMgr *mgr = &g_particle_mgr;
        mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
        particle_mgr_init(mgr, g_particle_prop_ops, base, 0x40000);
    }
    zanmato_init_state();
    particle_obj_pool_init(base + 0x228000, 100);
    zanmato_camera_init();
    effect_script_start(&g_scene_event_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);

    task = effect_task_alloc(zanmato_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    animated_particle_pool_init(base + 0x218000, 512);

    task = effect_task_alloc(zanmato_particle_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}
