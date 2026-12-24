/* Effect 09348: battle scene in which the caster makes its entrance. It is hidden at first, then rises from below the
 * ground with two particle models and lifts target 0 up. The models burst into pieces, and the caster and target 0
 * rise further and then drop to the ground, where the screen shakes and blurs. One script drives the scene, a second
 * one the camera. This init starts both scripts and the particle managers. */
#include "effect_script.h"
#include "particle_part_scene.h"
#include "p8_particle_setup.h"
#include "externs.h"

extern u8 g_particle_prop_ops_cfg0[];
extern u8 g_particle_prop_ops_cfg1[];
extern u8 g_particle_prop_ops_cfg2[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern s32 g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_particle_mgr_cfg1[];
extern u8 g_particle_mgr_cfg2[];
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern PartScene9348 *g_scene_work;
extern u8 g_work_mem[];

extern void particle_mgr_init(void *, void *, void *, s32);
extern void ifrit_summon_work_init(void);
extern void ifrit_summon_camera_init(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(s32);
extern u8 *effect_task_alloc(void *);
extern void effect_task_enqueue(void *);
extern void animated_particle_pool_init(void *, s32);
extern void ifrit_summon_script_task(void);
extern void ifrit_summon_particles_task(void);

s32 ifrit_summon_scene_init(void) {
    u8 *base = g_work_mem;
    u8 *p;
    P8PppMgr *t;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x80000;
    g_shape_packet_buf = base + 0x160000;
    g_scene_work = (PartScene9348 *)(base + 0x1C0000);

    t = (P8PppMgr *)g_particle_mgr_cfg0;
    t->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(t, g_particle_prop_ops_cfg0, base, 0x50000);

    t = (P8PppMgr *)g_particle_mgr_cfg1;
    t->cfg = P8ParticleConfig(g_effect_oef2_data, 1);
    particle_mgr_init(t, g_particle_prop_ops_cfg1, base + 0x50000, 0x10000);

    t = (P8PppMgr *)g_particle_mgr_cfg2;
    t->cfg = P8ParticleConfig(g_effect_oef2_data, 2);
    particle_mgr_init(t, g_particle_prop_ops_cfg2, base + 0x60000, 0x20000);

    ifrit_summon_work_init();
    ifrit_summon_camera_init();

    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);

    effect_set_map_color_mod(1);

    p = effect_task_alloc((void *)ifrit_summon_script_task);
    p[0x18] = 1;
    effect_task_enqueue(p);

    animated_particle_pool_init(base + 0x1A0000, 0x400);

    p = effect_task_alloc((void *)ifrit_summon_particles_task);
    p[0x18] = 2;
    effect_task_enqueue(p);

    return 0;
}
