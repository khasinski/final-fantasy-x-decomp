#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"

extern u8 g_packet_buf[];
extern u8 g_work_mem[];
extern void *g_packet_buf_start;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern struct Oef2Hdr *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_scene_task[];

extern void ego_targets_init_battle(int effectId);
extern void ego_effect_start_task(void *);

int banish_init(int effectId)
{
    HeapCfg *config;

    ego_targets_init_battle(effectId);
    g_packet_buf_start = g_packet_buf;

    ego_task_tag_init(&g_task_tag);
    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.pausable = 1;
    ego_ctrl_init(&g_effect_root, 0);

    op_oef2_set2(g_effect_oef2);
    config = P8ParticleConfig(g_effect_oef2, 0);
    g_particle_cfg = config;
    _pppInitData(config, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x200000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);

    ego_effect_start_task(g_scene_task);
    return 0;
}
