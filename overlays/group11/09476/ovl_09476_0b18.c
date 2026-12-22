#include "effect_script.h"
#include "p8_particle_setup.h"

extern u8 D_01B00040[];
extern EffectScriptWord D_01B00580[];
extern void D_01B00C18(P8Task *);
extern void D_01B00CA0(P8Task *);
extern P8PppMgr D_01B087A0;
extern void *D_01B087E0;
extern void *D_01B087E4;
extern EffectScript D_01B087E8;
extern void *D_01B08868;
extern u8 D_01B0EB10[];
extern u8 D_01BB2580[];

extern void func_01B00D08(void);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void particle_obj_pool_init(void *, int);

int ovl_09476_0b18(void)
{
    u8 *p = D_01BB2580;
    P8PppMgr *mgr = &D_01B087A0;
    P8Task *t;

    D_01B087E0 = 0;
    D_01B087E4 = p + 0xE0000;
    D_01B08868 = p + 0x29F400;
    mgr->cfg = P8ParticleConfig(D_01B0EB10, 0);
    particle_mgr_init(mgr, D_01B00040, p, 0xE0000);
    func_01B00D08();
    particle_obj_pool_init(p + 0x280000, 0x190);
    effect_script_start(&D_01B087E8, D_01B00580);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(D_01B00C18);
    t->group = 1;
    effect_task_enqueue(t);
    t = effect_task_alloc(D_01B00CA0);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
