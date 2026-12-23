#include "p8_particle_setup.h"
#include "particle_runtime.h"
/* Shared 09662/09455/09718 init routine (276 B, 09662 @ 0x01B04408). */

#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct { void *p; } PtrArg;
typedef struct { void *p0; int w1; } Arg2i;

extern void *g_4c;
extern T6_PrOps g_50;
extern void *g_4d8;
extern u8 g_8b0[];
extern u8 g_f10[];
extern HeapMgr g_edb0;
extern HeapCfg *g_eddc;
extern u8 g_heap1[];
extern u8 g_heap2[];

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(PtrArg *);
extern void fn_4ea8(Arg2i *);
extern void ego_effect_start_task(void *);

int ego_effect_init_cfg3_1m(void)
{
    Arg2i a2;
    PtrArg a1;

    ego_targets_init_battle();
    g_4c = g_heap2;
    a1.p = g_8b0;
    EgoTaskTag_init(&a1);
    a2.p0 = g_8c8;
    a2.w1 = 0;
    fn_4ea8(&a2);
    g_8c8[0x1B] = 1;
    a2.p0 = g_8e8;
    a2.w1 = 0;
    fn_4ea8(&a2);
    op_oef2_set2(g_4d8);
    g_eddc = P8ParticleConfig(g_4d8, 3);
    _pppInitData(g_eddc, &g_50);
    pppInitEnv(&g_edb0, g_eddc, g_heap1, 0x100000);
    op_oef2_tex_clut_cue_multi(g_4d8, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_4d8, 0, 1000, 2);
    ego_effect_start_task(g_f10);
    return 0;
}
