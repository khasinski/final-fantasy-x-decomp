#include "p8_particle_setup.h"
#include "particle_runtime.h"
/* 09387 init function (276 B). */
#include "common.h"

#include "ovl_resident.h"
extern T6_PrOps g_particle_prop_ops;
extern u8 *g_packet_buf_start;
extern void *g_effect_oef2;
extern u8 g_task_tag[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern u8 g_scene_task[];
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

extern void ego_targets_init_battle(int);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
extern void ego_effect_start_task_reset_frame(void *);

int ego_vanish_death_init(int id)
{
    void *arg0[4];
    void *arg10;
    u8 *s0;
    HeapCfg *v0;

    ego_targets_init_battle(id);
    g_packet_buf_start = g_packet_buf;
    arg10 = g_task_tag;
    EgoTaskTag_init(&arg10);

    s0 = g_scene_root;
    arg0[0] = s0;
    arg0[1] = 0;
    EgoCtrl_init(arg0);
    s0[0x1B] = 1;

    arg0[0] = g_effect_root;
    arg0[1] = 0;
    EgoCtrl_init(arg0);

    op_oef2_set2(g_effect_oef2);
    v0 = P8ParticleConfig(g_effect_oef2, 0);
    g_particle_cfg = v0;
    _pppInitData(v0, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 7, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    ego_effect_start_task_reset_frame(g_scene_task);
    return 0;
}
