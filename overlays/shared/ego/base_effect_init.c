#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
/* Shared P6 -O2 init helper (hash cf2484, 276B). */
#include "effect_scheduler.h"

#include "shared/battle/resident_api.h"
#include "scene_globals.h"
extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern struct EgoGroupEffect g_scene_task;
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

extern void ego_targets_init(void);
extern void ego_group_effect_start(struct EgoGroupEffect *);
extern void EgoCtrl_init(void *);
extern void EgoTaskTag_init(EgoTaskTag **);

int ego_effect_init(void)
{
    void *msg[2];
    EgoTaskTag *root;
    HeapCfg *p;

    ego_targets_init();
    g_packet_buf_start = g_packet_buf;
    root = &g_task_tag;
    EgoTaskTag_init(&root);

    msg[0] = &g_scene_root;
    msg[1] = 0;
    EgoCtrl_init(msg);
    g_scene_root.pausable = 1;

    msg[0] = &g_effect_root;
    msg[1] = 0;
    EgoCtrl_init(msg);

    op_oef2_set2(g_effect_oef2);
    p = P8ParticleConfig(g_effect_oef2, 0);
    g_particle_cfg = p;
    _pppInitData(p, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    ego_group_effect_start(&g_scene_task);
    return 0;
}
