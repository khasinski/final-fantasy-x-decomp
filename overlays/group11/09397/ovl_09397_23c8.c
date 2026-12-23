#include "ffx/model_work.h"
#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "p8_types.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad0000[0xE40];
    int wE40;
    float fE44;
    int wE48;
    int wE4C;
    u_long128 qE50;
    u8 pad0E60[0x330];
    u8 sub1190[0x2B0];
    int w1440;
    u8 pad1444[0x18];
    int w145C;
} Obj9397;

extern u8 D_01B90200[];
extern u8 D_01B00040[];
extern EffectScriptWord D_01B00718[];
extern int D_01B00808[];
extern int D_01B09D30;
extern P8PppMgr D_01B09D38;
extern u8 *D_01B09D78;
extern u8 *D_01B09D7C;
extern EffectScript D_01B09D80;
extern P8Motion D_01B09DE0;
extern int D_01B09DF4;
extern Obj9397 *D_01B09E00;
extern u8 *D_01B09E04;
extern u8 *D_01B09E08;
extern u8 D_01B0F490[];

extern void effect_targets_init_field(int);
extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_obj_pool_init(void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_light_mgr_init(void *);
extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern void effect_light_mgr_restore(void *);
struct Chr;
extern struct Chr *effect_target_get_handle(int);
extern void effect_target_set_calc_norm(int, int);
extern void effect_target_set_draw_en_effect(int, int);
extern void Ch_ClutCreate(struct Chr *);
struct T6_PackBuf;
extern void op_chara_hsv_make(struct Chr *chr, struct T6_PackBuf *buf);

void dissolve_death_script_task(P8Task *a0);
void dissolve_death_particles_task(P8Task *);
void dissolve_death_work_init(void);
void dissolve_death_cleanup(void);
void dissolve_death_build_mdc(void);
void dissolve_death_init_hsv(void);

int dissolve_death_scene_init(void)
{
    u8 *base = D_01B90200;
    P8PppMgr *s0;
    P8Task *task;

    D_01B09D78 = 0;
    D_01B09D7C = base + 0x40000;
    D_01B09E04 = base + 0x180000;
    D_01B09E08 = base + 0x1C0000;
    D_01B09E00 = (Obj9397 *)(base + 0x1C6800);
    D_01B00808[0] = 0x14;
    D_01B00808[1] = 0;
    effect_targets_init_field(D_01B09D30);

    s0 = &D_01B09D38;
    s0->cfg = P8ParticleConfig(D_01B0F490, 0);
    particle_mgr_init(s0, D_01B00040, base, 0x40000);
    dissolve_death_work_init();
    dissolve_death_build_mdc();
    dissolve_death_init_hsv();
    particle_obj_pool_init(base + 0x1C4000, 0x20);
    effect_script_start(&D_01B09D80, D_01B00718);
    effect_set_map_color_mod(1);

    task = effect_task_alloc(dissolve_death_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    effect_light_mgr_init(D_01B09E00->sub1190);

    task = effect_task_alloc(dissolve_death_particles_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}

void dissolve_death_script_task(P8Task *a0)
{
    Obj9397 *s1 = D_01B09E00;
    int s0 = effect_script_run(&D_01B09D80);

    effect_motion_seq_update(&D_01B09DE0);
    if (s0 == 1) {
        s1->w145C = 1;
        dissolve_death_cleanup();
        effect_task_free(a0);
    }
}

void dissolve_death_particles_task(P8Task *task)
{
    Obj9397 *s0 = D_01B09E00;

    if (particle_mgr_update(&D_01B09D38, D_01B09D7C) == 1 && s0->w145C == 1) {
        MsEffectTerminate(D_01B09D30);
    }
}

void dissolve_death_work_init(void)
{
    Obj9397 *s0 = D_01B09E00;

    s0->wE40 = 0;
    s0->fE44 = effect_target_get_yaw(-1);
    s0->wE48 = 0;
    s0->wE4C = 0;
    effect_target_get_pos(-1, &s0->qE50, 3);
    s0->w1440 = 0;
    s0->w145C = 0;
    D_01B09DF4 = 1;
}

void dissolve_death_cleanup(void)
{
    effect_light_mgr_restore(D_01B09E00->sub1190);
    Ch_ClutDispose(effect_target_get_handle(-1));
    effect_target_set_calc_norm(-1, 0);
    effect_target_set_draw_en_effect(-1, 0);
}

void dissolve_death_build_mdc(void)
{
    struct Chr *s0 = effect_target_get_handle(-1);

    Ch_TextureSetImageBase(s0, -1, 0x3C00);
    Ch_TextureSetClutBase(s0, -1, 0x2EE0);
    op_mdc_all_make_delhide(D_01B09E04, s0, 1, 0);
    Ch_TextureSetImageBase(s0, -1, -1);
    Ch_TextureSetClutBase(s0, -1, -1);
    effect_target_set_calc_norm(-1, 1);
}

void dissolve_death_init_hsv(void)
{
    struct Chr *s0 = effect_target_get_handle(-1);

    Ch_ClutCreate(s0);
    op_chara_hsv_make(s0, (struct T6_PackBuf *)D_01B09E08);
}
