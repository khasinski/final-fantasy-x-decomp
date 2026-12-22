#include "effect_script.h"
#include "p8_particle_setup.h"

extern u8 D_01B00040[];
extern EffectScriptWord D_01B007C8[];
extern P8PppMgr D_01B0A228;
extern int D_01B0A268;
extern u8 *D_01B0A26C;
extern EffectScript D_01B0A270;
extern u8 *D_01B0A310;
extern u8 *D_01B0A314;
extern u8 *D_01B0A318;
extern u8 D_01B12090[];
extern u8 D_01BF7380[];

extern void func_01B01C18(P8Task *);
extern void func_01B01D00(P8Task *);
extern void func_01B01D80(void);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void animated_particle_pool_init(void *, int);
extern void particle_obj_pool_init(void *, int);

int func_01B01AE0(void)
{
    u8 *p = D_01BF7380;
    P8PppMgr *mgr;
    P8Task *t;

    D_01B0A268 = 0;
    D_01B0A26C = p + 0x40000;
    D_01B0A318 = p + 0x140000;
    D_01B0A314 = p + 0x180000;
    D_01B0A310 = p + 0x1F5000;
    mgr = &D_01B0A228;
    mgr->cfg = P8ParticleConfig(D_01B12090, 0);
    particle_mgr_init(mgr, D_01B00040, p, 0x40000);
    func_01B01D80();
    particle_obj_pool_init(p + 0x1F0000, 0x40);
    effect_script_start(&D_01B0A270, D_01B007C8);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(func_01B01C18);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(p + 0x1E8000, 0x100);
    t = effect_task_alloc(func_01B01D00);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
