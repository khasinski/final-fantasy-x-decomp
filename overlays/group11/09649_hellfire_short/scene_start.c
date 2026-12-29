/* Effect 09649 (Hellfire): starts the scene of the short version; 09351 is the full one. It sets up particles, camera
 * and the effect script, which a task runs every frame. The caster throws a slab of 18 pieces at the targets, which
 * hang high above the ground and turn slowly; there the slab breaks apart. Then the targets fall one after the other,
 * and each takes its damage when it hits the ground, with an impact effect and a screen shake. */
#include "shared/particle/particle_config.h"
#include "shared/script/effect_script.h"
#include "shared/particle/model_particle_scene.h"
#include "shared/battle/resident_api.h"

extern u8 g_sound_oef2_data[];
extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern P8PppMgr g_particle_mgr;
extern s32 g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern ParticleScene9649 *g_scene_work;
extern u8 *g_ground_slab_mesh;
extern u8 *g_shape_packet_buf;
extern u8 g_effect_oef2_data[];

extern void hellfire_script_task(P8Task *);
extern void hellfire_particle_task(P8Task *);
extern void hellfire_init_arena_layout(void);
extern void hellfire_camera_init(void);
extern void effect_set_map_color_mod(s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void *animated_particle_pool_init(void *, s32);

s32 hellfire_scene_start(void)
{
    u8 *work;
    P8PppMgr *manager;
    P8Task *task;

    op_oef2_set2(g_sound_oef2_data);
    work = g_work_mem;
    g_particle_heap_buf = 0;
    g_ppp_packet_buf = work + 0x40000;
    g_shape_packet_buf = work + 0x160000;
    g_ground_slab_mesh = work + 0x190000;
    g_scene_work = (ParticleScene9649 *)(work + 0x220000);
    manager = &g_particle_mgr;
    manager->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(manager, g_particle_prop_ops, work, 0x40000);
    hellfire_init_arena_layout();
    hellfire_camera_init();
    effect_set_map_color_mod(1);
    effect_script_start(&g_scene_script, g_scene_script_code);
    task = effect_task_alloc(hellfire_script_task);
    task->group = 1;
    effect_task_enqueue(task);
    animated_particle_pool_init(work + 0x210000, 0x200);
    task = effect_task_alloc(hellfire_particle_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}
