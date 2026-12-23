#include "p8_particle_setup.h"
#include "effect_script.h"
#include "common.h"

extern u8 D_01C11440[];
extern u8 D_01B00040[];
extern EffectScriptWord D_01B00720[];
extern EffectScriptWord D_01B00830[];
extern P8PppMgr D_01B0A350;
extern s32 D_01B0A390;
extern u8 *D_01B0A394;
extern EffectScript D_01B0A398;
extern EffectScript D_01B0A3F8;
extern u8 *D_01B0A478;
extern u8 *D_01B0A47C;
extern u8 *D_01B0A480;
extern u8 D_01B0FB90[];

extern void particle_mgr_init(void *, void *, void *, s32);
extern void diamond_dust_short_init_state(void);
extern void diamond_dust_camera_init(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(s32);
extern u8 *effect_task_alloc(void (*)(void));
extern void effect_task_enqueue(void *);
extern void animated_particle_pool_init(void *, s32);
extern void diamond_dust_script_task(void);
extern void diamond_dust_particle_task(void);

s32 diamond_dust_short_scene_start(void) {
    u8 *s1 = D_01C11440;
    P8PppMgr *s0 = &D_01B0A350;
    u8 *p;

    D_01B0A390 = 0;
    D_01B0A394 = s1 + 0x40000;
    D_01B0A480 = s1 + 0x1C0000;
    D_01B0A47C = s1 + 0x1E0000;
    D_01B0A478 = s1 + 0x230000;
    s0->cfg = P8ParticleConfig(D_01B0FB90, 0);
    particle_mgr_init(s0, D_01B00040, s1, 0x40000);
    diamond_dust_short_init_state();
    diamond_dust_camera_init();
    effect_script_start(&D_01B0A398, D_01B00720);
    effect_script_start(&D_01B0A3F8, D_01B00830);
    effect_set_map_color_mod(1);
    p = effect_task_alloc(diamond_dust_script_task);
    p[0x18] = 1;
    effect_task_enqueue(p);
    animated_particle_pool_init(s1 + 0x220000, 0x200);
    p = effect_task_alloc(diamond_dust_particle_task);
    p[0x18] = 2;
    effect_task_enqueue(p);
    return 0;
}
