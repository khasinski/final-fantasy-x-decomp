#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/api.h"
#include "shared/ego/character/targets_init.h"
#include "shared/battle/resident_api.h"

extern u8 g_ground_omd_buf[];
extern u8 g_work_mem[];
extern T6_PrOps g_particle_prop_ops;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern u8 g_scene_task[];
extern HeapMgr g_particle_heap_mgr;
extern void *g_packet_buf_start;
extern struct Oef2Hdr *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern void *g_ground_omd;

int heave_init(int id)
{
    u8 *base;

    ego_targets_init_battle(id);
    base = g_ground_omd_buf;
    g_ground_omd = base;
    g_packet_buf_start = base + 0x40000;
    ego_task_tag_init(&g_task_tag);
    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.pausable = 1;
    ego_ctrl_init(&g_effect_root, 0);
    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 0x3E8, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 0x3E8, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, OEF2_TABLE_SOUNDS, 2), 0, 2);
    ego_effect_start_task(g_scene_task);
    return 0;
}
