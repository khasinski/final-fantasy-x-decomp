#include "p8_particle_setup.h"
#include "common.h"
#include "ffx/op_timed.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x22];
    u8 b22;
    u8 pad23[0x0D];
} EntryEB80;

extern u8 g_sym_1d1c6d0[];
extern void *g_ptr_1b2fbd0;
extern void *g_ptr_004c;
extern u8 g_sym_0f58[];
extern u8 g_sym_0f70[];
extern u8 g_sym_0fb0[];
extern struct Oef2Hdr *g_word_0960;
extern P8PppCfg *g_word_1b2eb7c;
extern u8 g_sym_0050[];
extern struct HeapMgr g_sym_1b2eb50;
extern u8 g_sym_1c1c6d0[];
extern EntryEB80 g_arr_1b2eb80[87];
extern void *g_ptrs_09c0[];
extern u8 g_tbl_0b20[];
extern u8 ego_random_debris_particle_step[];
extern int g_word_0b84;
extern u8 g_sym_1b1ace8[];
extern u8 g_sym_1b1aca8[];
extern void ixion_summon_update(void *arg0, void *arg1);
extern int g_word_1b2fbd8;

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void g_fn_13180(void *);
extern void _pppInitData(P8PppCfg *, void *);
extern void pppInitEnv(struct HeapMgr *, P8PppCfg *, void *, int);
extern int MsSetChrVisibleAppear(int, int);
extern void ixion_summon_scene_start(void *);
extern void ixion_summon_camera_start(void *);

int ixion_summon_init(void)
{
    u8 pad00[0x10];
    void *m1[4];
    void *m2_0;
    void *m2_1;
    int i;
    (void)pad00;

    ego_targets_init_battle();
    {
        u8 *p = g_sym_1d1c6d0;
        g_ptr_1b2fbd0 = p;
        g_ptr_004c = p + 0x5190;
    }
    op_wot_triger(1);

    m2_0 = g_sym_0f40;
    EgoTaskTag_init(&m2_0);
    m2_1 = g_sym_0f58;
    EgoTaskTag_init(&m2_1);

    m1[0] = g_sym_0f70;
    m1[1] = 0;
    g_fn_13180(m1);
    g_sym_0f70[0x1B] = 1;

    m1[0] = g_sym_0f90;
    m1[1] = 0;
    g_fn_13180(m1);
    g_sym_0f90[0x1B] = 1;

    m1[0] = g_sym_0fb0;
    m1[1] = 0;
    g_fn_13180(m1);

    m1[0] = g_sym_0fd0;
    m1[1] = 0;
    g_fn_13180(m1);

    op_oef2_set2(g_word_0960);
    g_word_1b2eb7c = P8ParticleConfig(g_word_0960, 0);
    _pppInitData(g_word_1b2eb7c, g_sym_0050);
    pppInitEnv(&g_sym_1b2eb50, g_word_1b2eb7c, g_sym_1c1c6d0, 0x100000);

    for (i = 86; i >= 0; i--) {
        g_arr_1b2eb80[i].b22 = 0;
        g_ptrs_09c0[g_tbl_0b20[i]] = ego_random_debris_particle_step;
    }

    op_oef2_tex_clut_cue_multi(g_word_0960, 0, 9, 2);
    op_oef2_sound_cue_multi(g_word_0960, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_word_0960, 6, 5), 0, 2);
    MsSetChrVisibleAppear(g_word_0b84, 1);
    MsSetChrVisible(g_word_0b84, 0);
    ixion_summon_scene_start(g_sym_1b1ace8);
    ixion_summon_camera_start(g_sym_1b1aca8);
    Ch_DrawSetSituation(MsGetChrHandle(g_word_0b84), 255);
    g_word_1b2fbd8 = op_func_before_wot_set(ixion_summon_update, 0, 0, 0);
    return 0;
}
