/* Effect 09476 (Wakizashi): starts the scene of the sword attack: its particles, its effect script and the two tasks
 * that run them. The script plays the caster's motion with a glint at the sword, then the slash, a particle with a
 * glowing ribbon along the blade. Three frames later one wave per target flies from the caster to that target; when
 * it arrives, a particle applies the damage. */
#include "shared/script/effect_script.h"
#include "shared/particle/particle_config.h"

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern void wakizashi_script_task(P8Task *);
extern void wakizashi_particle_task(P8Task *);
extern P8PppMgr g_particle_mgr;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern struct WakizashiScene *g_scene;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern void wakizashi_init_state(void);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void particle_obj_pool_init(void *, int);

int wakizashi_scene_start(void)
{
    u8 *heap = g_work_mem;
    P8PppMgr *mgr = &g_particle_mgr;
    P8Task *task;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = heap + 0xE0000;
    g_scene = (struct WakizashiScene *)(heap + 0x29F400);
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, heap, 0xE0000);
    wakizashi_init_state();
    particle_obj_pool_init(heap + 0x280000, 0x190);
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);
    task = effect_task_alloc(wakizashi_script_task);
    task->group = 1;
    effect_task_enqueue(task);
    task = effect_task_alloc(wakizashi_particle_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}
