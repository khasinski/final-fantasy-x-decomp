#include "p8_particle_setup.h"
#include "effect_script.h"
#include "scene.h"
#include "externs.h"

extern u8 D_01B00040[];
extern EffectScriptWord D_01B00458[];
extern void D_01B01648(P8Task *);
extern void D_01B016F0(P8Task *);
extern void *D_01B08FD0;
extern EffectScript D_01B08FD8;
extern void *D_01B0905C;
extern u8 D_01B84980[];

extern void func_01B01760(void);
extern void effect_set_map_color_mod(int);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void animated_particle_pool_init(void *, int);

int effect_script_anim_scene_init(void)
{
    P8PppMgr *mgr;
    u8 *p = D_01B84980;
    P8Task *t;

    D_01B08FD0 = p;
    D_01B08FD4 = p + 0x40000;
    mgr = &D_01B08F90;
    D_01B09060 = p + 0x140000;
    D_01B0905C = p + 0x180000;
    D_01B09058 = (SceneWork_09438 *)(p + 0x1F8000);
    mgr->cfg = P8ParticleConfig(&D_01B0F660, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B08FD0, 0x40000);
    func_01B01760();
    effect_script_start(&D_01B08FD8, D_01B00458);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(D_01B01648);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(p + 0x1E8000, 0x200);
    t = effect_task_alloc(D_01B016F0);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
