#include "p8_particle_setup.h"
#include "particle_runtime.h"
/* 09387 init function (276 B). */
#include "common.h"

#include "ovl_resident.h"
extern T6_PrOps g_ovl_50;
extern u8 *g_ovl_4c;
extern void *g_ovl_668;
extern u8 g_ovl_a30[];
extern u8 g_ovl_a48[];
extern u8 g_ovl_a68[];
extern u8 g_ovl_19e8[];
extern HeapMgr g_ovl_d390;
extern HeapCfg *g_ovl_d3bc;
extern u8 g_heap_b700[];
extern u8 g_heap_1ce_b700[];

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void fn_ovl_3488(void *);
extern void ego_effect_start_task_reset_frame(void *);

int ego_vanish_death_init(void)
{
    void *arg0[4];
    void *arg10;
    u8 *s0;
    HeapCfg *v0;

    ego_targets_init_battle();
    g_ovl_4c = g_heap_1ce_b700;
    arg10 = g_ovl_a30;
    EgoTaskTag_init(&arg10);

    s0 = g_ovl_a48;
    arg0[0] = s0;
    arg0[1] = 0;
    fn_ovl_3488(arg0);
    s0[0x1B] = 1;

    arg0[0] = g_ovl_a68;
    arg0[1] = 0;
    fn_ovl_3488(arg0);

    op_oef2_set2(g_ovl_668);
    v0 = P8ParticleConfig(g_ovl_668, 0);
    g_ovl_d3bc = v0;
    _pppInitData(v0, &g_ovl_50);
    pppInitEnv(&g_ovl_d390, g_ovl_d3bc, g_heap_b700, 0x100000);
    op_oef2_tex_clut_cue_multi(g_ovl_668, 0, 7, 2);
    op_oef2_sound_cue_multi(g_ovl_668, 0, 1000, 2);
    ego_effect_start_task_reset_frame(g_ovl_19e8);
    return 0;
}
