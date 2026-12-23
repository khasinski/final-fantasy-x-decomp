#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "p8_types.h"

typedef struct {
    u8 pad0[0xD38];
    int wD38;
} Work9435_09435;

extern u8 D_01B00040[];
extern EffectScriptWord D_01B00628[];
extern void *D_01B00924;
extern int D_01B09178;
extern P8PppMgr D_01B09180;
extern int D_01B091C0;
extern void *D_01B091C4;
extern EffectScript D_01B091C8;
extern P8Motion D_01B09228;
extern Work9435_09435 *D_01B09248;
extern void *D_01B0924C;
extern u8 D_01B0ED00[];
extern u8 D_01B6F700[];

extern void MsEffectTerminate(int);
extern void slice_dice_init_state(void);
extern void slice_dice_restore_target_weights(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(void *);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern int particle_mgr_update(P8PppMgr *, void *);
extern void shape_draw_work_reset(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern int effect_script_run(EffectScript *);
extern void animated_particle_pool_init(void *, int);
extern int animated_particle_pool_get_active_count(void);

void slice_dice_script_task(P8Task *);
void slice_dice_particle_task(P8Task *);

int slice_dice_scene_start(void)
{
    u8 *base = D_01B6F700;
    P8PppMgr *ctx = &D_01B09180;
    P8Task *t;

    D_01B091C4 = base + 0x40000;
    D_01B091C0 = 0;
    D_01B0924C = base + 0x140000;
    D_01B09248 = (Work9435_09435 *)(base + 0x190000);
    ctx->cfg = P8ParticleConfig(D_01B0ED00, 0);
    particle_mgr_init(ctx, D_01B00040, base, 0x40000);
    slice_dice_init_state();
    effect_script_start(&D_01B091C8, D_01B00628);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(slice_dice_script_task);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(base + 0x180000, 0x200);
    t = effect_task_alloc(slice_dice_particle_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void slice_dice_script_task(P8Task *a0)
{
    Work9435_09435 *w = D_01B09248;
    int r0;
    int r1;

    shape_draw_work_reset();
    D_01B00924 = D_01B0924C;
    r0 = effect_script_run(&D_01B091C8);
    r1 = effect_motion_seq_update(&D_01B09228);
    if (r0 != 0 && r1 != 0) {
        w->wD38 = 1;
        slice_dice_restore_target_weights();
        effect_task_free(a0);
    }
}

void slice_dice_particle_task(P8Task *task)
{
    Work9435_09435 *w = D_01B09248;
    int r = particle_mgr_update(&D_01B09180, D_01B091C4);

    if (r == 1 && animated_particle_pool_get_active_count() == 0 && w->wD38 == 1) {
        MsEffectTerminate(D_01B09178);
    }
}
