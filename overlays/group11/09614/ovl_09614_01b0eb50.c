#include "p8_particle_setup.h"
#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x22];
    u8 b22;
    u8 pad23[0x0D];
} SlotEB50;

extern u8 g_sym_1d04720[];
extern void *g_ptr_004c;
extern void *g_ptr_1b1e640;
extern u8 g_sym_0f40[];
extern u8 g_sym_0f58[];
extern u8 g_sym_0f70[];
extern u8 g_sym_0f90[];
extern u8 g_sym_0fb0[];
extern u8 g_sym_0fd0[];
extern struct Oef2Hdr *g_word_0960;
extern u8 g_sym_0050[];
extern P8PppCfg *g_word_1b1d5ec;
extern struct HeapMgr g_sym_1b1d5c0;
extern u8 g_sym_1c04720[];
extern void *g_ptrs_09c0[];
extern SlotEB50 g_arr_1b1d5f0[];
extern u8 g_tbl_0b20[];
extern u8 ego_random_debris_particle_step[];
extern int g_word_0b84;
extern u8 g_sym_1b0ace8[];
extern u8 g_sym_1b0aca8[];

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void g_fn_12188(void *);
extern void _pppInitData(P8PppCfg *, void *);
extern void pppInitEnv(struct HeapMgr *, P8PppCfg *, void *, int);
extern int MsSetChrVisibleAppear(int, int);
extern void ego_effect_start_task_reset_frame(void *);
extern void ixion_summon_camera_start(void *);

int dark_ixion_summon_init(void)
{
    void *msg[4];
    void *p1;
    void *p2;
    int i;

    ego_targets_init_battle();

    g_ptr_1b1e640 = g_sym_1d04720;
    g_ptr_004c = g_sym_1d04720 + 0x5190;

    p1 = g_sym_0f40;
    EgoTaskTag_init(&p1);
    p2 = g_sym_0f58;
    EgoTaskTag_init(&p2);

    msg[0] = g_sym_0f70;
    msg[1] = 0;
    g_fn_12188(msg);
    g_sym_0f70[27] = 1;

    msg[0] = g_sym_0f90;
    msg[1] = 0;
    g_fn_12188(msg);
    g_sym_0f90[27] = 1;

    msg[0] = g_sym_0fb0;
    msg[1] = 0;
    g_fn_12188(msg);

    msg[0] = g_sym_0fd0;
    msg[1] = 0;
    g_fn_12188(msg);

    op_oef2_set2(g_word_0960);
    g_word_1b1d5ec = P8ParticleConfig(g_word_0960, 0);
    _pppInitData(g_word_1b1d5ec, g_sym_0050);
    pppInitEnv(&g_sym_1b1d5c0, g_word_1b1d5ec, g_sym_1c04720, 0x100000);

    for (i = 86; i >= 0; i--) {
        g_arr_1b1d5f0[i].b22 = 0;
        g_ptrs_09c0[g_tbl_0b20[i]] = ego_random_debris_particle_step;
    }

    op_oef2_tex_clut_cue_multi(g_word_0960, 0, 9, 2);
    op_oef2_sound_cue_multi(g_word_0960, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_word_0960, 6, 5), 0, 2);

    MsSetChrVisibleAppear(g_word_0b84, 1);
    MsSetChrVisible(g_word_0b84, 0);
    ego_effect_start_task_reset_frame(g_sym_1b0ace8);
    ixion_summon_camera_start(g_sym_1b0aca8);
    Ch_DrawSetSituation(MsGetChrHandle(g_word_0b84), 255);

    return 0;
}
