#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x54];
    int f54;
    u8 pad58[0x8];
} SubBF0;

typedef struct {
    u8 pad00[0xAB0];
    float posab0[4];
    u8 padac0[0x130];
    SubBF0 subbf0;
    u8 padc50[0x44];
    float fc94;
    int fc98;
    int fc9c;
    int fca0;
    int fca4;
    int done;
} Work9434_09434_0d38;

extern Work9434_09434_0d38 *g_work;
extern EffectScript g_seq;
extern P8Motion g_77e8;
extern void *g_ptr1;
extern int g_eff_handle;
extern u8 g_680[];
extern int g_77fc;

extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void ovl_0ed0(void);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern int effect_target_get_chr_id(int);
extern void effect_sound_follower_start(void *, void *, void *, int);

void spiral_cut_script_task(void *task)
{
    Work9434_09434_0d38 *w = g_work;
    int a = effect_script_run(&g_seq);
    int b = effect_motion_seq_update(&g_77e8);

    if (a != 0 && b != 0) {
        w->done = 1;
        ovl_0ed0();
        effect_task_free(task);
    }
}

void spiral_cut_particle_task(void)
{
    Work9434_09434_0d38 *w = g_work;

    if (particle_mgr_update(g_mgr, g_ptr1) == 1 && w->done == 1) {
        MsEffectTerminate(g_eff_handle);
    }
}

void spiral_cut_init_state(void)
{
    Work9434_09434_0d38 *w = g_work;
    SubBF0 *sub = &w->subbf0;

    effect_target_get_pos(-1, w->posab0, 0);
    w->fc94 = effect_target_get_yaw(-1);
    w->fca4 = MsGetDamageLimit(g_eff_handle, effect_target_get_chr_id(0));
    effect_sound_follower_start(sub, g_res_data, g_680, 1);
    sub->f54 = -1;
    w->fc9c = -1;
    w->done = 0;
    g_77fc = 1;
}
