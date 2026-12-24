#include "p8_particle_setup.h"
#include "effect_script.h"
#include "common.h"
#include "paired_scene.h"

typedef struct {
    u8 pad00[4];
    s32 count;
    u8 pad08[12];
    u8 arr[256];
} Sym0ee8;

extern Sym0ee8 g_targets;
extern u8 g_buf_base[];
extern u8 *g_ppp_packet_buf;
extern s32 g_particle_heap_buf;
extern u8 *g_shape_packet_buf;
extern u8 *g_slice_vertex_buf;
extern u8 *g_slice_tri_buf;
extern u8 *g_blade_mdc;
extern Scene9478 *g_scene;
extern P8PppMgr g_particle_mgr;
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern EffectScript g_data_01f0;
extern EffectScriptWord g_dat_0778[];
extern EffectScript g_camera_script;
extern EffectScriptWord g_camera_script_code[];
extern void zanmato_script_task(P8Task *);
extern void zanmato_particle_task(P8Task *);

extern void particle_mgr_init(void *a0, void *a1, void *a2, s32 a3);
extern void zanmato_init_state(void);
extern void particle_obj_pool_init(void *a0, s32 a1);
extern void zanmato_camera_init(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(s32 a0);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void animated_particle_pool_init(void *a0, s32 a1);

s32 zanmato_scene_start(void)
{
    s32 i;
    P8Task *task;
    u8 *base = g_buf_base;
    Sym0ee8 *sym = &g_targets;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x130000;
    g_slice_vertex_buf = base + 0x150000;
    g_slice_tri_buf = base + 0x190000;
    g_blade_mdc = base + 0x210000;
    g_scene = (Scene9478 *)(base + 0x22FD00);

    for (i = sym->count - 1; i >= 0; i--) {
        sym->arr[i + 1] = sym->arr[i];
    }
    sym->count++;

    {
        P8PppMgr *d1a8 = &g_particle_mgr;
        d1a8->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
        particle_mgr_init(d1a8, g_particle_prop_ops, base, 0x40000);
    }
    zanmato_init_state();
    particle_obj_pool_init(base + 0x228000, 100);
    zanmato_camera_init();
    effect_script_start(&g_data_01f0, g_dat_0778);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);

    task = effect_task_alloc(zanmato_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    animated_particle_pool_init(base + 0x218000, 512);

    task = effect_task_alloc(zanmato_particle_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}
