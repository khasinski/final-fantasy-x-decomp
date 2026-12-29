/* Effect 09427: starts a single particle effect at the world origin and ends when it is over. The scene script has
 * only two instructions, a call of ice_crack_start_cb and a stop. The camera, target and sound instructions in the
 * other files of this directory belong to the shared effect script interpreter. No battle command uses it. */
#include "shared/script/effect_script.h"
#include "shared/particle/particle_config.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScript g_ovl_script;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_script_particles_poll(P8Task *);

int ice_crack_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8Task *task;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    effect_script_start(&g_ovl_script, g_scene_script_code);
    task = effect_task_alloc(effect_script_particles_poll);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}
