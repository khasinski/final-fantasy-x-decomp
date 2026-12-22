#include "effect_script.h"
#include "scene.h"
#include "p8_particle_setup.h"

extern u8 D_01B00040[];
extern EffectScriptWord D_01B006A8[];
extern EffectScriptWord D_01B00820[];
extern P8PppMgr D_01B08FE0;
extern int D_01B09020;
extern u8 *D_01B09024;
extern EffectScript D_01B09028;
extern EffectScript D_01B09088;
extern Scene9642 *D_01B09148;
extern u8 *D_01B0914C;
extern u8 D_01B0E8A0[];
extern u8 D_01BF7400[];

extern void func_01B01058(P8Task *task);
extern void func_01B01140(P8Task *task);
extern void func_01B011A8(void);
extern void func_01B01358(void);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void animated_particle_pool_init(void *, int);

int func_01B00F30(void)
{
    u8 *mem = D_01BF7400;
    P8PppMgr *e = &D_01B08FE0;
    P8Task *t;

    D_01B09024 = mem + 0x40000;
    D_01B09020 = 0;
    D_01B0914C = mem + 0x120000;
    D_01B09148 = (Scene9642 *)(mem + 0x180000);
    e->cfg = P8ParticleConfig(D_01B0E8A0, 0);
    particle_mgr_init(e, D_01B00040, mem, 0x40000);
    func_01B011A8();
    func_01B01358();
    effect_script_start(&D_01B09028, D_01B006A8);
    effect_script_start(&D_01B09088, D_01B00820);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(func_01B01058);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(mem + 0x160000, 0x400);
    t = effect_task_alloc(func_01B01140);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
