#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "p8_types.h"

typedef struct {
    u8 pad000[0x390];
    u8 sub390[0x270];
    int w600;
    u8 pad604[0x24];
    int w628;
    u8 pad62C[0x24];
    int w650;
    int w654;
    int w658;
    int w65C;
    int w660;
    int w664;
} Obj9517;

extern u8 D_01B83780[];
extern u8 D_01B00040[];
extern EffectScriptWord D_01B00608[];
extern void effect_task_terminate_after_delay(P8Task *);
extern P8PppMgr D_01B086E8;
extern u8 *D_01B08728;
extern u8 *D_01B0872C;
extern EffectScript D_01B08730;
extern P8Motion D_01B08790;
extern int D_01B087A4;
extern Obj9517 *D_01B087B0;
extern u8 *D_01B087B4;
extern u8 D_01B0DF20[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_build_target_mdc_vram_3c00(void);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_light_mgr_init(void *);
extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern void effect_motion_seq_end(P8Motion *, int);
extern void effect_light_mgr_restore(void *);

void giga_graviton_script_task(P8Task *a0);
void giga_graviton_particles_task(P8Task *a0);
void giga_graviton_work_init(void);
void giga_graviton_cleanup(void);

int giga_graviton_scene_init(void)
{
    u8 *base = D_01B83780;
    P8PppMgr *s0;
    P8Task *task;

    D_01B08728 = base;
    D_01B0872C = base + 0x40000;
    D_01B087B4 = base + 0x140000;
    D_01B087B0 = (Obj9517 *)(base + 0x1A0000);
    s0 = &D_01B086E8;
    s0->cfg = P8ParticleConfig(D_01B0DF20, 0);
    particle_mgr_init(s0, D_01B00040, D_01B08728, 0x40000);
    giga_graviton_work_init();
    effect_script_start(&D_01B08730, D_01B00608);
    effect_build_target_mdc_vram_3c00();
    effect_set_map_color_mod(1);

    task = effect_task_alloc(giga_graviton_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    effect_light_mgr_init(D_01B087B0->sub390);

    task = effect_task_alloc(giga_graviton_particles_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}

void giga_graviton_script_task(P8Task *a0)
{
    Obj9517 *s1 = D_01B087B0;
    int s0 = effect_script_run(&D_01B08730);
    int v1 = effect_motion_seq_update(&D_01B08790);

    if (s0 == 1 && v1 == 1) {
        s1->w664 = 1;
        giga_graviton_cleanup();
        effect_task_free(a0);
    }
}

void giga_graviton_particles_task(P8Task *a0)
{
    Obj9517 *s0 = D_01B087B0;

    if (particle_mgr_update(&D_01B086E8, D_01B0872C) == 1 && s0->w664 == 1) {
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}

void giga_graviton_work_init(void)
{
    Obj9517 *v0 = D_01B087B0;

    v0->w658 = 200;
    v0->w664 = 0;
    v0->w660 = 60;
    v0->w65C = 60;
    v0->w600 = 0;
    v0->w628 = 0;
    D_01B087A4 = 1;
    v0->w654 = 0;
    v0->w650 = 0;
}

void giga_graviton_cleanup(void)
{
    Obj9517 *s0 = D_01B087B0;

    effect_motion_seq_end(&D_01B08790, 0);
    effect_light_mgr_restore(s0->sub390);
}
