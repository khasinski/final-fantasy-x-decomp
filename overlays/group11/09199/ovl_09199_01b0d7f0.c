#include "ego_targets_init.h"
#include "p8_particle_setup.h"
#include "scene.h"

#include "ovl_resident.h"
#include "externs.h"
extern void *g_packet_buf_start;
extern u8 g_particle_prop_ops[];
extern struct Oef2Hdr *g_effect_oef2;
extern EgoNode g_node_0cf0;
extern EgoNode g_precam_scene_root;
extern EgoNode g_node_0d30;
extern EgoNode g_precam_effect_root;
extern struct HeapMgr g_particle_heap_mgr;
extern P8PppCfg *g_sym_c15c;
extern u8 g_buf_start[];
extern u8 g_packet_buf[];

extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
extern void ego_effect_start_task_reset_frame(void *);
extern void thors_hammer_camera_start(IxionCamera *);

extern void _pppInitData(P8PppCfg *, void *);
extern void pppInitEnv(struct HeapMgr *, P8PppCfg *, void *, int);

int ego_effect_init_1m_no_mask4(int id)
{
    void *m[4];
    void *p1;
    void *p2;

    ego_targets_init_battle(id);
    g_packet_buf_start = g_packet_buf;
    p1 = g_precam_task_tag;
    EgoTaskTag_init(&p1);
    p2 = g_task_tag;
    EgoTaskTag_init(&p2);

    m[0] = &g_node_0cf0;
    m[1] = 0;
    EgoCtrl_init(m);
    g_node_0cf0.b1B = 1;

    m[0] = &g_precam_scene_root;
    m[1] = 0;
    EgoCtrl_init(m);
    g_precam_scene_root.b1B = 1;

    m[0] = &g_node_0d30;
    m[1] = 0;
    EgoCtrl_init(m);

    m[0] = &g_precam_effect_root;
    m[1] = 0;
    EgoCtrl_init(m);

    op_oef2_set2(g_effect_oef2);
    g_sym_c15c = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_sym_c15c, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_sym_c15c, g_buf_start, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    ego_effect_start_task_reset_frame(&g_scene_task);
    thors_hammer_camera_start(&g_camera_task);
    yiSetDrawMask(yiGetDrawMask() & ~4);
    return 0;
}
