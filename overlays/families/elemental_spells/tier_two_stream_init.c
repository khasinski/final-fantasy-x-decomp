/* EE Battle-Effect Overlay: group 0x11, file 09127 (shared by 8 P6 overlays)
 * .text: 0x01B019E8..0x01B01BC4 (1 function, 476B).
 */
#include "shared/ego/character/targets_init.h"
#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern void *g_effect_oef2;
extern u8 g_target_ids;
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoChrPos g_target_pos;
extern EgoChrAng g_target_ang;
extern EgoChrScl g_target_scale;
extern EgoStdMat g_target_mat;
extern u8 g_scene_task[];
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

extern void ego_effect_start_task(void *);

int ego_effect_init_with_stream(int id)
{
    u8 b;

    ego_targets_init_battle(id);
    g_packet_buf_start = g_packet_buf;

    ego_task_tag_init(&g_task_tag);

    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.pausable = 1;

    ego_ctrl_init(&g_effect_root, 0);

    ego_chr_pos_init(&g_target_pos, &g_scene_root);
    ego_chr_ang_init(&g_target_ang, &g_scene_root);
    ego_chr_scl_init(&g_target_scale, &g_scene_root);

    b = g_target_ids;
    g_target_pos.chrId = b;
    g_target_ang.chrId = b;
    g_target_scale.chrId = b;

    ego_std_mat_init(&g_target_mat, &g_scene_root, &g_root_mat, &g_target_pos.base, &g_target_ang.base,
                     &g_target_scale.base);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, OEF2_TABLE_SOUNDS, 1), 0, 2);
    ego_effect_start_task(g_scene_task);
    return 0;
}
