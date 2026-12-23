#include "p8_particle_setup.h"
#include "effect_script.h"
#include "common.h"

extern u8 D_01C35380[];
extern u8 D_01B00040[];
extern EffectScriptWord D_01B00740[];
extern EffectScriptWord D_01B00A90[];
extern P8PppMgr D_01B0BC30;
extern int D_01B0BC70;
extern u8 *D_01B0BC74;
extern EffectScript D_01B0BC78;
extern EffectScript D_01B0BCD8;
extern u8 *D_01B0BD58;
extern u8 *D_01B0BD5C;
extern u8 *D_01B0BD60;
extern u8 D_01B123A0[];

extern void diamond_dust_script_task(void);
extern void diamond_dust_particle_task(void);
extern void diamond_dust_init_state(void);
extern void diamond_dust_capture_shiva_mdc(void);
extern void diamond_dust_camera_init(void);
extern void effect_set_map_color_mod(int);
extern u8 *effect_task_alloc(void (*)(void));
extern void effect_task_enqueue(void *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void animated_particle_pool_init(void *, int);

int diamond_dust_scene_start(void)
{
    u8 *s1 = D_01C35380;
    P8PppMgr *s0;
    u8 *p;

    D_01B0BC70 = 0;
    D_01B0BC74 = s1 + 0x40000;
    D_01B0BD60 = s1 + 0x1C0000;
    D_01B0BD5C = s1 + 0x1E0000;
    D_01B0BD58 = s1 + 0x230000;
    s0 = &D_01B0BC30;
    s0->cfg = P8ParticleConfig(D_01B123A0, 0);
    particle_mgr_init(s0, D_01B00040, s1, 0x40000);
    diamond_dust_init_state();
    diamond_dust_capture_shiva_mdc();
    diamond_dust_camera_init();
    effect_script_start(&D_01B0BC78, D_01B00740);
    effect_script_start(&D_01B0BCD8, D_01B00A90);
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
