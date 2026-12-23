#include "effect_script.h"
#include "p8_particle_setup.h"

extern u8 D_01B00040[];
extern EffectScriptWord D_01B00580[];
extern void wakizashi_script_task(P8Task *);
extern void wakizashi_particle_task(P8Task *);
extern P8PppMgr D_01B087A0;
extern void *D_01B087E0;
extern void *D_01B087E4;
extern EffectScript D_01B087E8;
extern void *D_01B08868;
extern u8 D_01B0EB10[];
extern u8 D_01BB2580[];

extern void wakizashi_init_state(void);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void particle_obj_pool_init(void *, int);

int wakizashi_scene_start(void)
{
    u8 *p = D_01BB2580;
    P8PppMgr *mgr = &D_01B087A0;
    P8Task *t;

    D_01B087E0 = 0;
    D_01B087E4 = p + 0xE0000;
    D_01B08868 = p + 0x29F400;
    mgr->cfg = P8ParticleConfig(D_01B0EB10, 0);
    particle_mgr_init(mgr, D_01B00040, p, 0xE0000);
    wakizashi_init_state();
    particle_obj_pool_init(p + 0x280000, 0x190);
    effect_script_start(&D_01B087E8, D_01B00580);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(wakizashi_script_task);
    t->group = 1;
    effect_task_enqueue(t);
    t = effect_task_alloc(wakizashi_particle_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
