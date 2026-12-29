/* The unit symbol maps relocate these shared entry points for each scene. */
#include "shared/script/effect_script.h"
#include "shared/particle/particle_config.h"

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern P8PppMgr g_particle_mgr;
extern void *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern MeshSceneWork *g_scene_work;
extern u8 *g_shape_packet_buf;
extern u8 *g_shiva_mdc;
extern u8 *g_prop_mdc;
extern u8 g_effect_oef2_data[];

extern void mesh_scene_script_task(P8Task *task);
extern void shiva_summon_particle_task(P8Task *task);
extern void shiva_summon_capture_shiva_mdc(void);
extern void mesh_scene_init_state(void);
extern void shiva_summon_camera_init(void);
extern void effect_set_map_color_mod(s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void *animated_particle_pool_init(void *, s32);

s32 three_pass_mesh_scene_init(void)
{
    u8 *s1 = g_work_mem;
    P8PppMgr *particles;
    P8Task *p;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = s1 + 0x40000;
    g_shape_packet_buf = s1 + 0x120000;
    g_shiva_mdc = s1 + 0x160000;
    g_prop_mdc = s1 + 0x1A0000;
    g_scene_work = (MeshSceneWork *)(s1 + 0x1D0000);
    particles = &g_particle_mgr;
    particles->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(particles, g_particle_prop_ops, s1, 0x40000);
    shiva_summon_capture_shiva_mdc();
    mesh_scene_init_state();
    shiva_summon_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);
    p = effect_task_alloc(mesh_scene_script_task);
    p->group = 1;
    effect_task_enqueue(p);
    animated_particle_pool_init(s1 + 0x1B0000, 0x400);
    p = effect_task_alloc(shiva_summon_particle_task);
    p->group = 2;
    effect_task_enqueue(p);
    return 0;
}
