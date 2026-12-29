/* Effect 09413: one particle effect on the ground under an actor of an event scene, turned as the actor is; no
 * command uses this effect. This init takes the actor that the event script has bound and starts a scene script whose
 * only step is field_aura_start_cb, which starts the particles. The effect ends when they are finished. */
#include "shared/particle/particle_config.h"

#include "shared/script/effect_script.h"
#include "common.h"

extern u32 g_effect_id;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern s32 g_targets[2];
extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScript g_scene_script;
extern P8PppMgr g_ovl_mgr;

extern void effect_targets_init_field(int);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_script_particles_poll(P8Task *);

s32 field_aura_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_targets[0] = 0x14;
    g_targets[1] = 0;
    effect_targets_init_field(g_effect_id);
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
