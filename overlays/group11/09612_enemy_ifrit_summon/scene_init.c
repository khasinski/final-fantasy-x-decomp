/* Effect 09612 (Summon): init of the scene in which the caster of a Summon command appears. It loads three particle
 * sets and starts two effect scripts, one for the scene and one for the camera. The script lifts the caster from
 * below the ground on two particle objects, breaks these into pieces, lets the caster go up and then drop to the
 * ground with a shake and blur. Part of its data is the same as in Hellfire (09607, 09351). */
#include "shared/script/effect_script.h"
#include "group11/09348_ifrit_summon/particle_part_scene.h"
#include "shared/particle/particle_config.h"
#include "scene_resources.h"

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
extern PartScene9612 *g_scene_work;
extern u8 g_work_mem[];

extern void particle_mgr_init(void *, void *, void *, s32);
extern void dark_ifrit_summon_work_init(void);
extern void ifrit_summon_camera_init(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void *animated_particle_pool_init(void *, s32);
extern void dark_ifrit_summon_script_task(P8Task *);
extern void ifrit_summon_particles_task(P8Task *);

s32 dark_ifrit_summon_scene_init(void) {
    u8 *base = g_work_mem;
    P8Task *task;
    P8PppMgr *t;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x80000;
    g_shape_packet_buf = base + 0x160000;
    g_scene_work = (PartScene9612 *)(base + 0x1C0000);

    t = (P8PppMgr *)g_particle_mgr_cfg0;
    t->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(t, g_particle_prop_ops_cfg0, base, 0x50000);

    t = (P8PppMgr *)g_particle_mgr_cfg1;
    t->cfg = P8ParticleConfig(g_effect_oef2_data, 1);
    particle_mgr_init(t, g_particle_prop_ops_cfg1, base + 0x50000, 0x10000);

    t = (P8PppMgr *)g_particle_mgr_cfg2;
    t->cfg = P8ParticleConfig(g_effect_oef2_data, 2);
    particle_mgr_init(t, g_particle_prop_ops_cfg2, base + 0x60000, 0x20000);

    dark_ifrit_summon_work_init();
    ifrit_summon_camera_init();

    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);

    effect_set_map_color_mod(1);

    task = effect_task_alloc(dark_ifrit_summon_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    animated_particle_pool_init(base + 0x1A0000, 0x400);

    task = effect_task_alloc(ifrit_summon_particles_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}
