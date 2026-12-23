#include "p8_particle_setup.h"
#include "effect_script.h"
#include "common.h"

extern u8 D_01C00A80[];
extern u8 D_01B00040[];
extern EffectScriptWord D_01B00788[];
extern P8PppMgr D_01B0A508;
extern s32 D_01B0A548;
extern u8 *D_01B0A54C;
extern EffectScript D_01B0A550;
extern u8 *D_01B0A5F0;
extern u8 *D_01B0A5F4;
extern u8 *D_01B0A5F8;
extern u8 D_01B12470[];

extern void blitz_ace_script_task(void);
extern void blitz_ace_particle_task(void);
extern void blitz_ace_init_state(void);
extern void effect_set_map_color_mod(s32);
extern u8 *effect_task_alloc(void (*)(void));
extern void effect_task_enqueue(void *);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void animated_particle_pool_init(void *, s32);
extern void particle_obj_pool_init(void *, s32);

s32 blitz_ace_scene_start(void)
{
    u8 *s1 = D_01C00A80;
    P8PppMgr *s0;
    u8 *p;

    D_01B0A548 = 0;
    D_01B0A54C = s1 + 0x040000;
    D_01B0A5F8 = s1 + 0x140000;
    D_01B0A5F4 = s1 + 0x180000;
    D_01B0A5F0 = s1 + 0x1F5000;
    s0 = &D_01B0A508;
    s0->cfg = P8ParticleConfig(D_01B12470, 0);
    particle_mgr_init(s0, D_01B00040, s1, 0x40000);
    blitz_ace_init_state();
    particle_obj_pool_init(s1 + 0x1F0000, 0x40);
    effect_script_start(&D_01B0A550, D_01B00788);
    effect_set_map_color_mod(1);
    p = effect_task_alloc(blitz_ace_script_task);
    p[0x18] = 1;
    effect_task_enqueue(p);
    animated_particle_pool_init(s1 + 0x1E8000, 0x100);
    p = effect_task_alloc(blitz_ace_particle_task);
    p[0x18] = 2;
    effect_task_enqueue(p);
    return 0;
}
