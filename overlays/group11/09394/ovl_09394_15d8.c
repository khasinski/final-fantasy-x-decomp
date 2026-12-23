#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "p8_types.h"

typedef struct {
    u8 pad000[0x980];
    int w980;
    float f984;
    int w988;
    int w98C;
    u8 sub990[0x2A0];
    u8 subC30[0x28C];
    int wEBC;
} Obj9394;

extern u8 D_01BCAB40[];
extern u8 D_01B00040[];
extern EffectScriptWord D_01B006C0[];
extern u8 *D_01B009A4;
extern int D_01B096D8;
extern P8PppMgr D_01B096E0;
extern int D_01B09720;
extern u8 *D_01B09724;
extern EffectScript D_01B09728;
extern P8Motion D_01B09788;
extern int D_01B0979C;
extern Obj9394 *D_01B097A8;
extern u8 *D_01B097AC;
extern u8 *D_01B097B0;
extern u8 D_01B0F2B0[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_build_target_mdc_vram_3c00(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_light_mgr_init(void *);
extern void animated_particle_pool_init(void *, int);
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern void MsEffectTerminate(int);
extern void effect_set_party_visible(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern void effect_light_mgr_restore(void *);

void metamorphosis2_script_task(P8Task *a0);
void metamorphosis2_particles_task(P8Task *);
void metamorphosis2_work_init(void);
void metamorphosis2_cleanup(void);

int metamorphosis2_scene_init(void)
{
    u8 *s1 = D_01BCAB40;
    P8PppMgr *s0;
    P8Task *task;

    D_01B09720 = 0;
    D_01B09724 = s1 + 0x40000;
    D_01B097B0 = s1 + 0x140000;
    D_01B097AC = s1 + 0x190000;
    D_01B097A8 = (Obj9394 *)(s1 + 0x210000);
    s0 = &D_01B096E0;
    s0->cfg = P8ParticleConfig(D_01B0F2B0, 0);
    particle_mgr_init(s0, D_01B00040, s1, 0x40000);
    metamorphosis2_work_init();
    effect_build_target_mdc_vram_3c00();
    effect_script_start(&D_01B09728, D_01B006C0);
    effect_set_map_color_mod(1);

    task = effect_task_alloc(metamorphosis2_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    effect_light_mgr_init(D_01B097A8->subC30);
    animated_particle_pool_init(s1 + 0x1D0000, 0x800);

    task = effect_task_alloc(metamorphosis2_particles_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}

void metamorphosis2_script_task(P8Task *a0)
{
    Obj9394 *s1 = D_01B097A8;
    int s0;
    int v1;

    shape_draw_work_reset();
    D_01B009A4 = D_01B097B0;
    s0 = effect_script_run(&D_01B09728);
    v1 = effect_motion_seq_update(&D_01B09788);
    if (s0 == 1 && v1 == 1) {
        s1->wEBC = 1;
        metamorphosis2_cleanup();
        effect_task_free(a0);
    }
}

void metamorphosis2_particles_task(P8Task *task)
{
    Obj9394 *s0 = D_01B097A8;

    if (particle_mgr_update(&D_01B096E0, D_01B09724) == 1 && s0->wEBC == 1) {
        MsEffectTerminate(D_01B096D8);
    }
}

void metamorphosis2_work_init(void)
{
    Obj9394 *s0 = D_01B097A8;

    effect_set_party_visible(0);
    s0->w980 = 0;
    s0->f984 = effect_target_get_yaw(-1);
    s0->w988 = 0;
    s0->w98C = 0;
    effect_target_get_pos(-1, s0->sub990, 3);
    s0->wEBC = 0;
    D_01B0979C = 1;
}

void metamorphosis2_cleanup(void)
{
    effect_light_mgr_restore(D_01B097A8->subC30);
    effect_set_party_visible(1);
}
