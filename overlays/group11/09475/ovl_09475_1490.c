#include "effect_script.h"
#include "p8_particle_setup.h"
#include "triangle_scene.h"
#include "externs.h"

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
extern void animated_particle_pool_init(void *, s32);

s32 kozuka_scene_start(void) {
    u8 *base = g_work_mem;
    P8PppMgr *t;
    SceneTask *p;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    g_target_mdc = (MdcHdr *)(base + 0x180000);
    g_caster_prop_mdc = (MdcHdr *)(base + 0x1D0000);
    g_embedded_knife_mdc = (MdcHdr *)(base + 0x1E0000);
    g_scene = (TriangleScene *)(base + 0x210000);

    t = (P8PppMgr *)g_particle_mgr;
    t->cfg = P8ParticleConfig(&g_effect_oef2_data, 0);
    particle_mgr_init(t, g_particle_prop_ops, base, 0x40000);

    kozuka_init_state();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);

    p = effect_task_alloc(kozuka_script_task);
    p->unk18 = 1;
    effect_task_enqueue(p);

    animated_particle_pool_init(base + 0x1F0000, 0x400);

    p = effect_task_alloc(kozuka_particle_task);
    p->unk18 = 2;
    effect_task_enqueue(p);

    return 0;
}
