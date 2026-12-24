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

extern Work9434_09434_0d38 *g_scene_work;
extern EffectScript g_scene_script;
extern P8Motion g_motion_seq;
extern void *g_ppp_packet_buf;
extern int g_effect_id;
extern u8 g_caster_sound_cmds[];
extern int g_motion_seq_done;

extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void ovl_0ed0(void);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern int effect_target_get_chr_id(int);
extern void effect_sound_follower_start(void *, void *, void *, int);

void spiral_cut_script_task(void *task)
{
    Work9434_09434_0d38 *w = g_scene_work;
    int a = effect_script_run(&g_scene_script);
    int b = effect_motion_seq_update(&g_motion_seq);

    if (a != 0 && b != 0) {
        w->done = 1;
        ovl_0ed0();
        effect_task_free(task);
    }
}

void spiral_cut_particle_task(void)
{
    Work9434_09434_0d38 *w = g_scene_work;

    if (particle_mgr_update(g_mgr, g_ppp_packet_buf) == 1 && w->done == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void spiral_cut_init_state(void)
{
    Work9434_09434_0d38 *w = g_scene_work;
    SubBF0 *sub = &w->subbf0;

    effect_target_get_pos(-1, w->posab0, 0);
    w->fc94 = effect_target_get_yaw(-1);
    w->fca4 = MsGetDamageLimit(g_effect_id, effect_target_get_chr_id(0));
    effect_sound_follower_start(sub, g_res_data, g_caster_sound_cmds, 1);
    sub->f54 = -1;
    w->fc9c = -1;
    w->done = 0;
    g_motion_seq_done = 1;
}
