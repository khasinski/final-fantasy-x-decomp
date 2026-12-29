/* Effect 09411: particles around one actor of an event scene; no command uses this effect. This init takes the actor
 * that the event script has bound and starts a scene script: two particle groups on attach point 2 of the actor, then
 * small particles from four other attach points at two moments of its motion, one group at the origin of the scene
 * and one on the ground under the actor. It ends when the particles are done. */
#include "shared/script/effect_script.h"
#include "shared/particle/particle_config.h"

extern u8 g_work_mem[];
extern int g_effect_id;
extern P8Targets g_targets;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_shape_packet_buf;
extern P8PppMgr g_particle_mgr;
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern EffectScript g_scene_script;
extern EffectScriptWord g_scene_script_code[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void effect_script_particles_poll(P8Task *);

extern void effect_targets_init_field(int);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void *simple_particle_pool_init(void *, int);

int klikk_appear_scene_init(void)
{
    u8 *p = g_work_mem;
    P8Task *t;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_shape_packet_buf = p + 0x140000;
    g_targets.chr = 0x14;
    g_targets.count = 0;
    effect_targets_init_field(g_effect_id);
    {
        P8PppMgr *mgr = &g_particle_mgr;
        mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
        particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    }
    effect_script_start(&g_scene_script, g_scene_script_code);
    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);
    simple_particle_pool_init(p + 0x160000, 0x100);
    t = effect_task_alloc(effect_script_particles_poll);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
