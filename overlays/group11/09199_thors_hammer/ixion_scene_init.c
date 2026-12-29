#include "shared/ego/character/targets_init.h"
#include "shared/particle/particle_config.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/camera/camera_scene.h"
#include "shared/battle/resident_api.h"

extern void *g_packet_buf_start;
extern u8 g_particle_prop_ops[];
extern struct Oef2Hdr *g_effect_oef2;
extern EgoTaskTag g_precam_task_tag;
extern EgoTaskTag g_task_tag;
extern EgoNode g_node_0cf0;
extern EgoNode g_precam_scene_root;
extern EgoNode g_node_0d30;
extern EgoNode g_precam_effect_root;
extern struct HeapMgr g_particle_heap_mgr;
extern P8PppCfg *g_particle_cfg;
extern u8 g_buf_start[];
extern u8 g_packet_buf[];

extern void ego_effect_start_task_reset_frame(void *);
extern void thors_hammer_camera_start(IxionCamera *);

extern void _pppInitData(P8PppCfg *, void *);
extern void pppInitEnv(struct HeapMgr *, P8PppCfg *, void *, int);

int ego_effect_init_1m_no_mask4(int id)
{
    ego_targets_init_battle(id);
    g_packet_buf_start = g_packet_buf;
    ego_task_tag_init(&g_precam_task_tag);
    ego_task_tag_init(&g_task_tag);

    ego_ctrl_init(&g_node_0cf0, 0);
    g_node_0cf0.pausable = 1;

    ego_ctrl_init(&g_precam_scene_root, 0);
    g_precam_scene_root.pausable = 1;

    ego_ctrl_init(&g_node_0d30, 0);
    ego_ctrl_init(&g_precam_effect_root, 0);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_buf_start, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    ego_effect_start_task_reset_frame(&g_scene_task);
    thors_hammer_camera_start(&g_camera_task);
    yiSetDrawMask(yiGetDrawMask() & ~4);
    return 0;
}
