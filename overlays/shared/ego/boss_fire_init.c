#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
#include "fire_heap_resources.h"
#include "api.h"
#include "shared/ego/character/targets_init.h"
#include "shared/battle/resident_api.h"

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];
extern u8 g_scene_task[];

int boss_fire_init(int id) {
    HeapCfg *p;

    ego_targets_init_battle(id);
    g_packet_buf_start = g_packet_buf;

    ego_task_tag_init(&g_task_tag);

    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.pausable = 1;

    ego_ctrl_init(&g_effect_root, 0);

    op_oef2_set2(g_effect_oef2);
    p = P8ParticleConfig(g_effect_oef2, 2);
    g_particle_cfg = p;
    _pppInitData(p, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    ego_group_effect_start(g_scene_task);
    return 0;
}
