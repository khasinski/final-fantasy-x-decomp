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

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
extern void pppFpIDoff(int);
extern void ego_effect_start_task_clear_frame(void *);

static __inline__ void call_d3a0(void *a) { void *m[1]; m[0] = a; EgoTaskTag_init(m); }
static __inline__ void call_51e8(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; EgoCtrl_init(m); }

int draws_sword_init(void)
{
    HeapCfg *cfg;

    ego_targets_init_battle();
    g_packet_buf_start = g_packet_buf;
    call_d3a0(D_01B00A20);
    call_51e8(D_01B00A38, 0);
    D_01B00A38[0x1B] = 1;
    call_51e8(D_01B00A58, 0);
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
