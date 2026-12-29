#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
/* Shared 09662/09455/09718 init routine (276 B, 09662 @ 0x01B04408). */

#include "task_and_control_init.h"

#include "shared/battle/resident_api.h"
extern EgoNode g_scene_root, g_effect_root;

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern void *g_effect_oef2;
extern EgoTaskTag g_task_tag;
extern u8 g_scene_task[];
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

extern void ego_targets_init_battle(int id);
extern void ego_effect_start_task(void *);

int ego_effect_init_cfg3_1m(int id)
{
    ego_targets_init_battle(id);
    g_packet_buf_start = g_packet_buf;
    ego_task_tag_init(&g_task_tag);
    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.pausable = 1;
    ego_ctrl_init(&g_effect_root, 0);
    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 3);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    ego_effect_start_task(g_scene_task);
    return 0;
}
