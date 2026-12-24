#include "p8_particle_setup.h"
#include "particle_runtime.h"
/* Shared 09662/09455/09718 init routine (276 B, 09662 @ 0x01B04408). */

#include "ego_init.h"

#include "ovl_resident.h"
extern EgoNode g_8c8, g_8e8;

extern void *g_4c;
extern T6_PrOps g_50;
extern void *g_effect_oef2;
extern EgoTaskTag g_task_tag;
extern u8 g_scene_task[];
extern HeapMgr g_edb0;
extern HeapCfg *g_particle_cfg;
extern u8 g_heap1[];
extern u8 g_heap2[];

extern void ego_targets_init_battle(int id);
extern void ego_effect_start_task(void *);

int ego_effect_init_cfg3_1m(int id)
{
    ego_targets_init_battle(id);
    g_4c = g_heap2;
    ego_task_tag_init(&g_task_tag);
    ego_ctrl_init(&g_8c8, 0);
    g_8c8.b1B = 1;
    ego_ctrl_init(&g_8e8, 0);
    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 3);
    _pppInitData(g_particle_cfg, &g_50);
    pppInitEnv(&g_edb0, g_particle_cfg, g_heap1, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    ego_effect_start_task(g_scene_task);
    return 0;
}
