#include "p8_particle_setup.h"
#include "effect_script.h"
#include "p8_types.h"

extern u8 D_01B72840[];
extern u8 D_01B00040[];
extern EffectScriptWord D_01B00568[];
extern int D_01B00628[];
extern int D_01B07E00;
extern P8PppMgr D_01B07E08;
extern int D_01B07E48;
extern u8 *D_01B07E4C;
extern EffectScript D_01B07E50;
extern u8 *D_01B07ED0;
extern u8 *D_01B07ED4;
extern u8 *D_01B07ED8;
extern u8 D_01B0D630[];

extern void effect_targets_init_field(int);
extern void particle_mgr_init(void *, void *, void *, int);
extern void boss_hsv_death_work_init(void);
extern void boss_hsv_death_build_mdc(void);
extern void boss_hsv_death_init_hsv(void);
extern void particle_obj_pool_init(void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void boss_hsv_death_script_task(P8Task *);
extern void boss_hsv_death_particles_task(P8Task *);

int boss_hsv_death_scene_init(void)
{
    u8 *s1 = D_01B72840;
    int *p = D_01B00628;
    P8PppMgr *s0;
    P8Task *task;

    D_01B07E48 = 0;
    D_01B07E4C = s1 + 0x40000;
    D_01B07ED4 = s1 + 0x180000;
    D_01B07ED8 = s1 + 0x1C0000;
    D_01B07ED0 = s1 + 0x1C6800;
    p[0] = 0x14;
    p[1] = 0;
    effect_targets_init_field(D_01B07E00);

    s0 = &D_01B07E08;
    s0->cfg = P8ParticleConfig(D_01B0D630, 0);
    particle_mgr_init(s0, D_01B00040, s1, 0x40000);
    boss_hsv_death_work_init();
    boss_hsv_death_build_mdc();
    boss_hsv_death_init_hsv();
    particle_obj_pool_init(s1 + 0x1C4000, 0x20);
    effect_script_start(&D_01B07E50, D_01B00568);
    effect_set_map_color_mod(1);

    task = effect_task_alloc(boss_hsv_death_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    task = effect_task_alloc(boss_hsv_death_particles_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}
