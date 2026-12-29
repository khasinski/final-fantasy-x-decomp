#include "ffx/oef2.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/ego/character/character_group.h"
#include "shared/ego/character/targets_init.h"
#include "shared/battle/resident_api.h"

extern u8 *g_packet_buf_start;
extern u8 *g_packet_buf_base;
extern u8 *g_packet_buf_default;
extern T6_PrOps g_particle_prop_ops[];
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoGroupEffect g_scene_task;
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern Oef2Hdr g_effect_oef2;
extern u8 g_tex_data_oef2[];
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

extern void ego_group_effect_start(EgoGroupEffect *);
extern void EgoCtrl_init(void *);
extern void EgoTaskTag_init(EgoTaskTag **);

int ego_effect_init(int id)
{
    void *msg[2];
    EgoTaskTag *root;
    HeapCfg *p;
    int i;
    int j;

    ego_targets_init_battle(id);
    g_packet_buf_start = g_packet_buf;
    g_packet_buf_base = g_packet_buf_default;
    root = &g_task_tag;
    EgoTaskTag_init(&root);

    msg[0] = &g_scene_root;
    msg[1] = 0;
    EgoCtrl_init(msg);
    msg[0] = &g_effect_root;
    msg[1] = 0;
    EgoCtrl_init(msg);

    op_oef2_set(&g_effect_oef2, g_tex_data_oef2);
    p = op_oef2_a_get(&g_effect_oef2, OEF2_TABLE_PARTICLES, 0);
    g_particle_cfg = p;
    _pppInitData(p, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    for (i = 0; i < 7; i++) {
        op_oef2_texture_load(op_oef2_a_get(&g_effect_oef2, OEF2_TABLE_TEXTURES, i), 1);
    }
    for (j = 0; j < 7; j++) {
        op_oef2_clut_load(op_oef2_a_get(&g_effect_oef2, OEF2_TABLE_CLUTS, j), 1);
    }
    ego_group_effect_start(&g_scene_task);
    return 0;
}
