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
extern void *g_effect_oef2;
extern u8 g_task_tag[];
extern u8 g_scene_task[];
extern HeapMgr g_edb0;
extern HeapCfg *g_particle_cfg;
extern u8 g_heap1[];
extern u8 g_heap2[];

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(PtrArg *);
extern void EgoCtrl_init(Arg2i *);
extern void ego_effect_start_task(void *);

int ego_effect_init_cfg3_1m(void)
{
    Arg2i a2;
    PtrArg a1;

    ego_targets_init_battle();
    g_4c = g_heap2;
    a1.p = g_task_tag;
    EgoTaskTag_init(&a1);
    a2.p0 = g_8c8;
    a2.w1 = 0;
    EgoCtrl_init(&a2);
    g_8c8[0x1B] = 1;
    a2.p0 = g_8e8;
    a2.w1 = 0;
    EgoCtrl_init(&a2);
    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 3);
    _pppInitData(g_particle_cfg, &g_50);
    pppInitEnv(&g_edb0, g_particle_cfg, g_heap1, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    ego_effect_start_task(g_scene_task);
    return 0;
}
