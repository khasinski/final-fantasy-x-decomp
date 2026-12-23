#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x54];
    int f54;
    u8 pad58[0x8];
} Sub750;

typedef struct {
    u8 pad00[0x5F0];
    float pos5f0[4];
    u8 pad600[0x150];
    Sub750 sub750;
    u8 pad7b0[0x40];
    float f7f0;
    int f7f4;
    int f7f8;
    int f7fc;
    int f800;
    int done;
} Work9491_09491_0d38;

extern Work9491_09491_0d38 *g_work;
extern EffectScript g_seq;
extern P8Motion g_7570;
extern int g_eff_handle;
extern u8 g_680[];
extern int g_7584;

extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void ovl_0ed0(void);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern int effect_target_get_chr_id(int);
extern void effect_sound_follower_start(void *, void *, void *, int);

void spiral_cut_script_task(void *task)
{
    Work9491_09491_0d38 *w = g_work;
    int a = effect_script_run(&g_seq);
    int b = effect_motion_seq_update(&g_7570);

    if (a != 0 && b != 0) {
        w->done = 1;
        ovl_0ed0();
        effect_task_free(task);
    }
}

void spiral_cut_particle_task(void)
{
    Work9491_09491_0d38 *w = g_work;

    if (particle_mgr_update(g_mgr, g_ptr1) == 1 && w->done == 1) {
        MsEffectTerminate(g_eff_handle);
    }
}

void spiral_cut_init_state(void)
{
    Work9491_09491_0d38 *w = g_work;
    Sub750 *sub = &w->sub750;

    effect_target_get_pos(-1, w->pos5f0, 0);
    w->f7f0 = effect_target_get_yaw(-1);
    w->f800 = MsGetDamageLimit(g_eff_handle, effect_target_get_chr_id(0));
    effect_sound_follower_start(sub, g_res_data, g_680, 1);
    sub->f54 = -1;
    w->f7fc = -1;
    w->done = 0;
    g_7584 = 1;
}
