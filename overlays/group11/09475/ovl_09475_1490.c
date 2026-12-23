#include "effect_script.h"
#include "p8_particle_setup.h"
#include "triangle_scene.h"
#include "externs.h"

extern u8 D_01B00040[];
extern EffectScriptWord D_01B00508[];
extern s32 D_01B09F60;
extern u8 *D_01B09F64;
extern EffectScript D_01B09F68;
extern u8 *D_01B0A06C;
extern u8 D_01B91140[];

extern void particle_mgr_init(void *, void *, void *, s32);
extern void kozuka_init_state(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(s32);
extern void animated_particle_pool_init(void *, s32);

s32 kozuka_scene_start(void) {
    u8 *base = D_01B91140;
    P8PppMgr *t;
    SceneTask *p;

    D_01B09F60 = 0;
    D_01B09F64 = base + 0x40000;
    D_01B0A06C = base + 0x140000;
    D_01B0A070 = (MdcHdr *)(base + 0x180000);
    D_01B0A074 = (MdcHdr *)(base + 0x1D0000);
    D_01B0A078 = (MdcHdr *)(base + 0x1E0000);
    D_01B0A068 = (TriangleScene *)(base + 0x210000);

    t = (P8PppMgr *)D_01B09F20;
    t->cfg = P8ParticleConfig(&D_01B0FCB0, 0);
    particle_mgr_init(t, D_01B00040, base, 0x40000);

    kozuka_init_state();
    effect_script_start(&D_01B09F68, D_01B00508);
    effect_set_map_color_mod(1);

    p = effect_task_alloc(kozuka_script_task);
    p->unk18 = 1;
    effect_task_enqueue(p);

    animated_particle_pool_init(base + 0x1F0000, 0x400);

    p = effect_task_alloc(kozuka_particle_task);
    p->unk18 = 2;
    effect_task_enqueue(p);

    return 0;
}
