#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/api.h"
#include "shared/ego/character/targets_init.h"

extern void *g_packet_buf_start;
extern u8 g_packet_buf[];
extern u8 g_work_mem[];
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern T6_PrOps g_particle_prop_ops;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_scene_task[];

int blast_punch_init(int id)
{
    HeapCfg *v0;

    ego_targets_init_battle(id);
    g_packet_buf_start = g_packet_buf;
    ego_task_tag_init(&g_task_tag);
    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.pausable = 1;
    ego_ctrl_init(&g_effect_root, 0);
    op_oef2_set2(g_effect_oef2);
    v0 = P8ParticleConfig(g_effect_oef2, 0);
    g_particle_cfg = v0;
    _pppInitData(v0, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x00100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, OEF2_TABLE_SOUNDS, 2), 0, 2);
    ego_effect_start_task(g_scene_task);
    return 0;
}
