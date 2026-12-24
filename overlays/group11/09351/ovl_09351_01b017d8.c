/* Effect 09351 (Hellfire): the caster leaps, dives and sends two beams into the ground, and a burst lifts all targets
 * into the air. It then shoots a fireball at them, tears a slab out of the map floor and throws it, so that it breaks
 * into 18 pieces. The targets fall down, and each takes its damage on landing. This init starts the script that
 * drives the scene and the two tasks that run it. */
#include "p8_particle_setup.h"
#include "effect_script.h"
#include "model_particle_scene.h"
#include "ovl_resident.h"

extern u8 g_se_oef2_data[];
extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern P8PppMgr g_particle_mgr;
extern s32 g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern ParticleScene9351 *g_scene_work;
extern struct YiMesh1854D8 *g_ground_slab_mesh;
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
extern void animated_particle_pool_init(void *, s32);

s32 hellfire_scene_start(void)
{
    u8 *s1;
    P8PppMgr *s0;
    P8Task *p;

    op_oef2_set2(g_se_oef2_data);
    s1 = g_work_mem;
    g_particle_heap_buf = 0;
    g_ppp_packet_buf = s1 + 0x40000;
    g_shape_packet_buf = s1 + 0x140000;
    g_ground_slab_mesh = (struct YiMesh1854D8 *)(s1 + 0x170000);
    g_scene_work = (ParticleScene9351 *)(s1 + 0x200000);
    s0 = &g_particle_mgr;
    s0->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(s0, g_particle_prop_ops, s1, 0x40000);
    hellfire_init_arena_layout();
    hellfire_camera_init();
    effect_set_map_color_mod(1);
    effect_script_start(&g_scene_script, g_scene_script_code);
    p = effect_task_alloc(hellfire_script_task);
    p->group = 1;
    effect_task_enqueue(p);
    animated_particle_pool_init(s1 + 0x1F0000, 0x200);
    p = effect_task_alloc(hellfire_particle_task);
    p->group = 2;
    effect_task_enqueue(p);
    return 0;
}
