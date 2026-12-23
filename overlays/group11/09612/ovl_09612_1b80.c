#include "effect_script.h"
#include "particle_part_scene.h"
#include "p8_particle_setup.h"
#include "externs.h"

extern u8 D_01B00040[];
extern u8 D_01B00658[];
extern u8 D_01B00A90[];
extern EffectScriptWord D_01B01048[];
extern EffectScriptWord D_01B013F8[];
extern s32 D_01B0A400;
extern u8 *D_01B0A404;
extern u8 D_01B0A408[];
extern u8 D_01B0A448[];
extern EffectScript D_01B0A488;
extern EffectScript D_01B0A4E8;
extern PartScene9612 *D_01B0A568;
extern u8 D_01C80100[];

extern void particle_mgr_init(void *, void *, void *, s32);
extern void dark_ifrit_summon_work_init(void);
extern void ifrit_summon_camera_init(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(s32);
extern u8 *effect_task_alloc(void *);
extern void effect_task_enqueue(void *);
extern void animated_particle_pool_init(void *, s32);
extern void dark_ifrit_summon_script_task(void);
extern void ifrit_summon_particles_task(void);

s32 dark_ifrit_summon_scene_init(void) {
    u8 *base = D_01C80100;
    u8 *p;
    P8PppMgr *t;

    D_01B0A400 = 0;
    D_01B0A404 = base + 0x80000;
    D_01B0A56C = base + 0x160000;
    D_01B0A568 = (PartScene9612 *)(base + 0x1C0000);

    t = (P8PppMgr *)D_01B0A3C0;
    t->cfg = P8ParticleConfig(D_01B0FC10, 0);
    particle_mgr_init(t, D_01B00040, base, 0x50000);

    t = (P8PppMgr *)D_01B0A408;
    t->cfg = P8ParticleConfig(D_01B0FC10, 1);
    particle_mgr_init(t, D_01B00658, base + 0x50000, 0x10000);

    t = (P8PppMgr *)D_01B0A448;
    t->cfg = P8ParticleConfig(D_01B0FC10, 2);
    particle_mgr_init(t, D_01B00A90, base + 0x60000, 0x20000);

    dark_ifrit_summon_work_init();
    ifrit_summon_camera_init();

    effect_script_start(&D_01B0A488, D_01B01048);
    effect_script_start(&D_01B0A4E8, D_01B013F8);

    effect_set_map_color_mod(1);

    p = effect_task_alloc((void *)dark_ifrit_summon_script_task);
    p[0x18] = 1;
    effect_task_enqueue(p);

    animated_particle_pool_init(base + 0x1A0000, 0x400);

    p = effect_task_alloc((void *)ifrit_summon_particles_task);
    p[0x18] = 2;
    effect_task_enqueue(p);

    return 0;
}
