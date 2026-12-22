#include "effect_script.h"
#include "ffx/oef2.h"
#include "p8_types.h"

extern u8 D_01BFBCC0[];
extern Oef2Hdr D_01B0EDE0;
extern u8 D_01B00040[];
extern EffectScript D_01B095A0;
extern EffectScriptWord D_01B00810[];
extern EffectScript D_01B09600;
extern EffectScriptWord D_01B009C0[];
extern void D_01B01A20(P8Task *);
extern void D_01B01AF0(P8Task *);
extern P8PppMgr D_01B09558;
extern void *D_01B09598;
extern void *D_01B0959C;
extern void *D_01B096A0;
extern void *D_01B096A4;
extern s32 D_01B096A8;

extern void particle_mgr_init(void *, void *, void *, int);
extern void func_01B01B58(void);
extern void func_01B01C50(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(int);
extern void particle_obj_pool_init(void *, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void animated_particle_pool_init(void *, int);

int func_01B018D8(void) {
    u8 *p = D_01BFBCC0;
    P8PppMgr *env = &D_01B09558;
    P8Task *t;

    D_01B09598 = 0;
    D_01B0959C = p + 0x40000;
    D_01B096A4 = p + 0x140000;
    D_01B096A0 = p + 0x1D1400;
    env->cfg = op_oef2_a_get(&D_01B0EDE0, 8, 0);
    particle_mgr_init(env, D_01B00040, p, 0x40000);
    func_01B01B58();
    func_01B01C50();
    effect_script_start(&D_01B095A0, D_01B00810);
    effect_script_start(&D_01B09600, D_01B009C0);
    effect_set_map_color_mod(1);
    D_01B096A8 = -1;
    particle_obj_pool_init(p + 0x1D0000, 16);
    t = effect_task_alloc(D_01B01A20);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(p + 0x1B0000, 1024);
    t = effect_task_alloc(D_01B01AF0);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
