#include "p8_particle_setup.h"
#include "effect_script.h"
#include "common.h"
#include "ovl_resident.h"

extern u8 D_01B88370[];
extern u8 D_01BA4000[];
extern u8 D_01B00040[];
extern EffectScriptWord D_01B006B8[];
extern P8PppMgr D_01B0B130;
extern s32 D_01B0B170;
extern u8 *D_01B0B174;
extern EffectScript D_01B0B178;
extern u8 *D_01B0B1F8;
extern u8 *D_01B0B1FC;
extern u8 *D_01B0B204;
extern u8 D_01B10960[];

extern void hellfire_script_task(void);
extern void hellfire_particle_task(void);
extern void hellfire_init_arena_layout(void);
extern void hellfire_camera_init(void);
extern void effect_set_map_color_mod(s32);
extern u8 *effect_task_alloc(void (*)(void));
extern void effect_task_enqueue(void *);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void animated_particle_pool_init(void *, s32);

s32 hellfire_scene_start(void)
{
    u8 *s1;
    P8PppMgr *s0;
    u8 *p;

    op_oef2_set2(D_01B88370);
    s1 = D_01BA4000;
    D_01B0B170 = 0;
    D_01B0B174 = s1 + 0x40000;
    D_01B0B204 = s1 + 0x160000;
    D_01B0B1FC = s1 + 0x190000;
    D_01B0B1F8 = s1 + 0x220000;
    s0 = &D_01B0B130;
    s0->cfg = P8ParticleConfig(D_01B10960, 0);
    particle_mgr_init(s0, D_01B00040, s1, 0x40000);
    hellfire_init_arena_layout();
    hellfire_camera_init();
    effect_set_map_color_mod(1);
    effect_script_start(&D_01B0B178, D_01B006B8);
    p = effect_task_alloc(hellfire_script_task);
    p[0x18] = 1;
    effect_task_enqueue(p);
    animated_particle_pool_init(s1 + 0x210000, 0x200);
    p = effect_task_alloc(hellfire_particle_task);
    p[0x18] = 2;
    effect_task_enqueue(p);
    return 0;
}
