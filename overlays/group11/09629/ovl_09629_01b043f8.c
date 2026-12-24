#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern void *g_packet_buf_start;
extern u8 g_packet_buf[];
extern u8 g_work_mem[];
extern HeapCfg *g_particle_cfg;
extern T6_PrOps g_particle_prop_ops;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_scene_task[];

extern void ego_targets_init_battle(int id);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
extern void pppFpIDoff(int);
extern void ego_effect_start_task_clear_frame(void *);

static __inline__ void task_tag_init(void *tag) { void *args[1]; args[0] = tag; EgoTaskTag_init(args); }
static __inline__ void ctrl_init(void *node, void *parent) { void *args[2]; args[0] = node; args[1] = parent; EgoCtrl_init(args); }

int draws_sword_init(int effect_id)
{
    HeapCfg *cfg;

    ego_targets_init_battle(effect_id);
    g_packet_buf_start = g_packet_buf;
    task_tag_init(D_01B00A20);
    ctrl_init(D_01B00A38, 0);
    D_01B00A38[0x1B] = 1;
    ctrl_init(D_01B00A58, 0);
    op_oef2_set2(D_01B00618);
    cfg = P8ParticleConfig(D_01B00618, 0);
    g_particle_cfg = cfg;
    _pppInitData(cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x00100000);
    op_oef2_tex_clut_cue_multi(D_01B00618, 0, 1000, 2);
    op_oef2_sound_cue_multi(D_01B00618, 0, 1000, 2);
    pppFpIDoff(21);
    pppFpIDoff(22);
    pppFpIDoff(31);
    pppFpIDoff(32);
    pppFpIDoff(33);
    pppFpIDoff(34);
    pppFpIDoff(35);
    pppFpIDoff(36);
    pppFpIDoff(37);
    pppFpIDoff(38);
    ego_effect_start_task_clear_frame(g_scene_task);
    return 0;
}
