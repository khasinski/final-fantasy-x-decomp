#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x1B];
    u8 b1B;
} Ovl9A8;

typedef struct {
    void *p00;
    void *p04;
} Arg8_09317_4498;

extern T6_PrOps g_particle_prop_ops;
extern u8 g_task_tag[];
extern Ovl9A8 g_scene_root;
extern u8 g_effect_root[];
extern u8 g_scene_task[];
extern void *g_packet_buf_start;
extern void *g_effect_oef2;
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern void *g_ground_omd;
extern u8 g_work_mem[];
extern u8 g_ground_omd_buf[];

extern void ego_targets_init_battle(void);
extern void ego_effect_start_task(void *);
extern void EgoCtrl_init(Arg8_09317_4498 *);
extern void EgoTaskTag_init(Arg4 *);

int double_reaper_init(void)
{
    Arg8_09317_4498 a0;
    Arg4 a1;
    u8 *p;

    ego_targets_init_battle();
    p = g_ground_omd_buf;
    g_ground_omd = p;
    g_packet_buf_start = p + 0x40000;
    a1.p00 = g_task_tag;
    EgoTaskTag_init(&a1);
    a0.p00 = &g_scene_root;
    a0.p04 = 0;
    EgoCtrl_init(&a0);
    g_scene_root.b1B = 1;
    a0.p00 = g_effect_root;
    a0.p04 = 0;
    EgoCtrl_init(&a0);
    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x200000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    ego_effect_start_task(g_scene_task);
    return 0;
}
