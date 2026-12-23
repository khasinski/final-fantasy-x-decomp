/* The unit symbol maps relocate these shared entry points for each scene. */
#include "effect_script.h"
#include "p8_particle_setup.h"

extern u8 D_01C0D9C0[];
extern u8 D_01B00040[];
extern EffectScriptWord D_01B006A8[];
extern EffectScriptWord D_01B00A40[];
extern P8PppMgr D_01B0C700;
extern s32 D_01B0C740;
extern u8 *D_01B0C744;
extern EffectScript D_01B0C748;
extern EffectScript D_01B0C7A8;
extern MeshSceneWork *D_01B0C888;
extern u8 *D_01B0C88C;
extern u8 *D_01B0C890;
extern u8 *D_01B0C894;
extern u8 D_01B11E30[];

extern void func_01B036F0(P8Task *task);
extern void func_01B037F8(P8Task *task);
extern void func_01B03868(void);
extern void func_01B03928(void);
extern void func_01B03B28(void);
extern void effect_set_map_color_mod(s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void animated_particle_pool_init(void *, s32);

s32 three_pass_mesh_scene_init(void)
{
    u8 *s1 = D_01C0D9C0;
    P8PppMgr *s0;
    P8Task *p;

    D_01B0C740 = 0;
    D_01B0C744 = s1 + 0x40000;
    D_01B0C88C = s1 + 0x120000;
    D_01B0C890 = s1 + 0x160000;
    D_01B0C894 = s1 + 0x1A0000;
    D_01B0C888 = (MeshSceneWork *)(s1 + 0x1D0000);
    s0 = &D_01B0C700;
    s0->cfg = P8ParticleConfig(D_01B11E30, 0);
    particle_mgr_init(s0, D_01B00040, s1, 0x40000);
    func_01B03868();
    func_01B03928();
    func_01B03B28();
    effect_script_start(&D_01B0C748, D_01B006A8);
    effect_script_start(&D_01B0C7A8, D_01B00A40);
    effect_set_map_color_mod(1);
    p = effect_task_alloc(func_01B036F0);
    p->group = 1;
    effect_task_enqueue(p);
    animated_particle_pool_init(s1 + 0x1B0000, 0x400);
    p = effect_task_alloc(func_01B037F8);
    p->group = 2;
    effect_task_enqueue(p);
    return 0;
}
