#include "effect_script.h"
#include "particle_part_scene.h"
#include "p8_particle_setup.h"
#include "externs.h"

extern u8 D_01B00040[];
extern u8 D_01B00658[];
extern u8 D_01B00A90[];
extern EffectScriptWord D_01B01068[];
extern EffectScriptWord D_01B01528[];
extern s32 D_01B0AA00;
extern u8 *D_01B0AA04;
extern u8 D_01B0AA08[];
extern u8 D_01B0AA48[];
extern EffectScript D_01B0AA88;
extern EffectScript D_01B0AAE8;
extern PartScene9348 *D_01B0AB88;
extern u8 D_01C90000[];

extern void particle_mgr_init(void *, void *, void *, s32);
extern void func_01B020A0(void);
extern void func_01B02218(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(s32);
extern u8 *effect_task_alloc(void *);
extern void effect_task_enqueue(void *);
extern void animated_particle_pool_init(void *, s32);
extern void func_01B01F28(void);
extern void func_01B01FE8(void);

s32 func_01B01D80(void) {
    u8 *base = D_01C90000;
    u8 *p;
    P8PppMgr *t;

    D_01B0AA00 = 0;
    D_01B0AA04 = base + 0x80000;
    D_01B0AB8C = base + 0x160000;
    D_01B0AB88 = (PartScene9348 *)(base + 0x1C0000);

    t = (P8PppMgr *)D_01B0A9C0;
    t->cfg = P8ParticleConfig(D_01B10130, 0);
    particle_mgr_init(t, D_01B00040, base, 0x50000);

    t = (P8PppMgr *)D_01B0AA08;
    t->cfg = P8ParticleConfig(D_01B10130, 1);
    particle_mgr_init(t, D_01B00658, base + 0x50000, 0x10000);

    t = (P8PppMgr *)D_01B0AA48;
    t->cfg = P8ParticleConfig(D_01B10130, 2);
    particle_mgr_init(t, D_01B00A90, base + 0x60000, 0x20000);

    func_01B020A0();
    func_01B02218();

    effect_script_start(&D_01B0AA88, D_01B01068);
    effect_script_start(&D_01B0AAE8, D_01B01528);

    effect_set_map_color_mod(1);

    p = effect_task_alloc((void *)func_01B01F28);
    p[0x18] = 1;
    effect_task_enqueue(p);

    animated_particle_pool_init(base + 0x1A0000, 0x400);

    p = effect_task_alloc((void *)func_01B01FE8);
    p[0x18] = 2;
    effect_task_enqueue(p);

    return 0;
}
