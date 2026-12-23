#include "p8_particle_setup.h"
#include "effect_script.h"
#include "common.h"

typedef struct {
    u8 pad00[4];
    s32 count;
    u8 pad08[12];
    u8 arr[256];
} Sym0ee8;

extern Sym0ee8 g_sym_0ee8;
extern u8 g_buf_base[];
extern u8 *g_ptr_1ec;
extern s32 g_val_1e8;
extern u8 *g_ptr_2fc;
extern u8 *g_ptr_2f4;
extern u8 *g_ptr_2f8;
extern u8 *g_ptr_300;
extern u8 *g_ptr_2f0;
extern P8PppMgr g_sym_01a8;
extern u8 g_sym_67a0[];
extern u8 g_sym_0040[];
extern EffectScript g_data_01f0;
extern EffectScriptWord g_dat_0778[];
extern EffectScript g_sym_0250;
extern EffectScriptWord g_sym_0b30[];
extern u8 zanmato_script_task[];
extern u8 zanmato_particle_task[];

extern void particle_mgr_init(void *a0, void *a1, void *a2, s32 a3);
extern void zanmato_init_state(void);
extern void particle_obj_pool_init(void *a0, s32 a1);
extern void zanmato_camera_init(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(s32 a0);
extern u8 *effect_task_alloc(void *a0);
extern void effect_task_enqueue(u8 *a0);
extern void animated_particle_pool_init(void *a0, s32 a1);

s32 zanmato_scene_start(void)
{
    s32 i;
    u8 *p;
    u8 *base = g_buf_base;
    Sym0ee8 *sym = &g_sym_0ee8;

    g_val_1e8 = 0;
    g_ptr_1ec = base + 0x40000;
    g_ptr_2fc = base + 0x130000;
    g_ptr_2f4 = base + 0x150000;
    g_ptr_2f8 = base + 0x190000;
    g_ptr_300 = base + 0x210000;
    g_ptr_2f0 = base + 0x22FD00;

    for (i = sym->count - 1; i >= 0; i--) {
        sym->arr[i + 1] = sym->arr[i];
    }
    sym->count++;

    {
        P8PppMgr *d1a8 = &g_sym_01a8;
        d1a8->cfg = P8ParticleConfig(g_sym_67a0, 0);
        particle_mgr_init(d1a8, g_sym_0040, base, 0x40000);
    }
    zanmato_init_state();
    particle_obj_pool_init(base + 0x228000, 100);
    zanmato_camera_init();
    effect_script_start(&g_data_01f0, g_dat_0778);
    effect_script_start(&g_sym_0250, g_sym_0b30);
    effect_set_map_color_mod(1);

    p = effect_task_alloc(zanmato_script_task);
    p[24] = 1;
    effect_task_enqueue(p);

    animated_particle_pool_init(base + 0x218000, 512);

    p = effect_task_alloc(zanmato_particle_task);
    p[24] = 2;
    effect_task_enqueue(p);

    return 0;
}
