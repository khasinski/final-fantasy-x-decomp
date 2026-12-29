/* Effect 09475 (Kozuka): starts the effect script of the scene, whose steps are the other files here. The caster
 * throws three knives: triangle_choice.c chooses three triangles on the mesh of the first target,
 * impact_start.c starts a hit particle on each and applies the damage, and embedded_knives.c draws the knives stuck
 * in these triangles, so that they follow the target, until they fade out. */
#include "shared/script/effect_script.h"
#include "shared/particle/particle_config.h"
#include "knife_attachment.h"
#include "knife_particles.h"

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern s32 g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern u8 *g_shape_packet_buf;
extern u8 g_work_mem[];

extern void particle_mgr_init(void *, void *, void *, s32);
extern void kozuka_init_state(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(s32);
extern void *animated_particle_pool_init(void *, s32);

s32 kozuka_scene_start(void) {
    u8 *base = g_work_mem;
    P8PppMgr *mgr;
    P8Task *task;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    g_target_mdc = (MdcHdr *)(base + 0x180000);
    g_caster_prop_mdc = (MdcHdr *)(base + 0x1D0000);
    g_embedded_knife_mdc = (MdcHdr *)(base + 0x1E0000);
    g_scene = (TriangleScene *)(base + 0x210000);

    mgr = (P8PppMgr *)g_particle_mgr;
    mgr->cfg = P8ParticleConfig(&g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, base, 0x40000);

    kozuka_init_state();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);

    task = effect_task_alloc(kozuka_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    animated_particle_pool_init(base + 0x1F0000, 0x400);

    task = effect_task_alloc(kozuka_particle_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}
