/* Effect 09494 (Blitz Ace, underwater): init of the scene; an effect script drives the rest. The caster goes to the
 * first target and eight slashes each damage all targets. Then the game pauses for the timed input of the overdrive.
 * If it succeeds, the prop model 0x4029 is shot at the first target and damages all targets once more; otherwise that
 * part is left out. 09437 is the version above water. */
#include "shared/script/effect_script.h"
#include "shared/particle/particle_config.h"
#include "scene.h"

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern int g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern u8 *g_framebuffer_save_buf;
extern u8 *g_shape_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern void blitz_ace_script_task(P8Task *);
extern void blitz_ace_uw_particle_task(P8Task *);
extern void blitz_ace_uw_init_state(void);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void *animated_particle_pool_init(void *, int);
extern void particle_obj_pool_init(void *, int);

int blitz_ace_scene_start(void)
{
    u8 *p = g_work_mem;
    P8PppMgr *mgr;
    P8Task *t;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = p + 0x40000;
    g_shape_packet_buf = p + 0x140000;
    g_framebuffer_save_buf = p + 0x180000;
    g_scene_work = (BlitzAceWork *)(p + 0x1F5000);
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, p, 0x40000);
    blitz_ace_uw_init_state();
    particle_obj_pool_init(p + 0x1F0000, 0x40);
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(blitz_ace_script_task);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(p + 0x1E8000, 0x100);
    t = effect_task_alloc(blitz_ace_uw_particle_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
