/* Effect 09438 (Shooting Star): the init sets up the particles and starts the scene script. The caster runs to the
 * first target and skids to a stop in dust, the script waits for the overdrive input, and the impact applies the
 * damage to all targets. If the input was good and the hit inflicted a status, the first target flies away spinning
 * and disappears. Then the caster returns. Also used by 09440 (Banishing Blade). */
#include "shared/particle/particle_config.h"
#include "shared/script/effect_script.h"
#include "overdrive_blade_scene.h"
#include "overdrive_blade_effect_runtime.h"

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern void effect_scene_script_task(P8Task *);
extern void effect_scene_particle_task(P8Task *);
extern void *g_particle_heap_buf;
extern EffectScript g_scene_script;
extern void *g_framebuffer_save_buf;
extern u8 g_work_mem[];

extern void effect_scene_init_state(void);
extern void effect_set_map_color_mod(int);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void *animated_particle_pool_init(void *, int);

int effect_script_anim_scene_init(void)
{
    P8PppMgr *mgr;
    u8 *p = g_work_mem;
    P8Task *t;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr = &g_particle_mgr;
    g_shape_packet_buf = p + 0x140000;
    g_framebuffer_save_buf = p + 0x180000;
    g_scene_work = (SceneWork_09438 *)(p + 0x1F8000);
    mgr->cfg = P8ParticleConfig(&g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    effect_scene_init_state();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(effect_scene_script_task);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(p + 0x1E8000, 0x200);
    t = effect_task_alloc(effect_scene_particle_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
