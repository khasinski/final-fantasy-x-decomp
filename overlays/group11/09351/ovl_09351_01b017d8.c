#include "p8_particle_setup.h"
#include "effect_script.h"
#include "model_particle_scene.h"
#include "ovl_resident.h"

extern u8 D_01BE9C10[];
extern u8 D_01CA3EC0[];
extern u8 D_01B00040[];
extern EffectScriptWord D_01B009A0[];
extern P8PppMgr D_01B0D6B8;
extern s32 D_01B0E7A0;
extern u8 *D_01B0E7A4;
extern EffectScript D_01B0E7A8;
extern ParticleScene9351 *D_01B0E828;
extern struct YiMesh1854D8 *D_01B0E82C;
extern u8 *D_01B0E834;
extern u8 D_01B13FE0[];

extern void func_01B01908(P8Task *);
extern void func_01B019B8(P8Task *);
extern void func_01B01A20(void);
extern void func_01B022D0(void);
extern void effect_set_map_color_mod(s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void animated_particle_pool_init(void *, s32);

s32 func_01B017D8(void)
{
    u8 *s1;
    P8PppMgr *s0;
    P8Task *p;

    op_oef2_set2(D_01BE9C10);
    s1 = D_01CA3EC0;
    D_01B0E7A0 = 0;
    D_01B0E7A4 = s1 + 0x40000;
    D_01B0E834 = s1 + 0x140000;
    D_01B0E82C = (struct YiMesh1854D8 *)(s1 + 0x170000);
    D_01B0E828 = (ParticleScene9351 *)(s1 + 0x200000);
    s0 = &D_01B0D6B8;
    s0->cfg = P8ParticleConfig(D_01B13FE0, 0);
    particle_mgr_init(s0, D_01B00040, s1, 0x40000);
    func_01B01A20();
    func_01B022D0();
    effect_set_map_color_mod(1);
    effect_script_start(&D_01B0E7A8, D_01B009A0);
    p = effect_task_alloc(func_01B01908);
    p->group = 1;
    effect_task_enqueue(p);
    animated_particle_pool_init(s1 + 0x1F0000, 0x200);
    p = effect_task_alloc(func_01B019B8);
    p->group = 2;
    effect_task_enqueue(p);
    return 0;
}
