#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x1B];
    u8 b1B;
} NodeC38;

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern void *g_effect_oef2;
extern u8 g_task_tag[];
extern NodeC38 g_scene_root;
extern u8 g_effect_root[];
extern u8 g_scene_task[];
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern void *g_ground_omd;
extern u8 g_work_mem[];
extern u8 g_ground_omd_buf[];

extern void ego_targets_init_battle(void);
extern void ego_effect_start_task(void *);
extern void EgoCtrl_init(void *);
extern void EgoTaskTag_init(void **);

int meteor_init(void)
{
    void *args[2];
    void *p;
    u8 *base;

    ego_targets_init_battle();
    base = g_ground_omd_buf;
    g_ground_omd = base;
    g_packet_buf_start = base + 0x40000;

    p = g_task_tag;
    EgoTaskTag_init(&p);

    args[0] = &g_scene_root;
    args[1] = 0;
    EgoCtrl_init(args);
    g_scene_root.b1B = 1;

    args[0] = g_effect_root;
    args[1] = 0;
    EgoCtrl_init(args);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 0x10, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    ego_effect_start_task(g_scene_task);
    return 0;
}
