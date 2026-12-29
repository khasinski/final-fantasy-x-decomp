/* Effect 09523: init of a small scene without a battle command. Its effect script starts the same particle four times
 * at a fixed place of the map: it is stopped after 15, 40 and 16 frames and started again, and the fourth one plays
 * to its end. The start and stop callbacks are in explosion.c. No characters are moved and no damage is applied. */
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

int baaj_door_expl_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    effect_script_start(&g_ovl_script, g_scene_script_code);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
