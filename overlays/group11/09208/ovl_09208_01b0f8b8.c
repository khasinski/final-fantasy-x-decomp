#include "p8_particle_setup.h"
#include "common.h"

#include "ovl_resident.h"
extern void *g_packet_buf_start;
extern u8 g_particle_prop_ops[];
extern struct Oef2Hdr *g_effect_oef2;
extern u8 g_precam_task_tag[];
extern u8 g_task_tag[];
extern u8 g_scene_root[];
extern u8 g_precam_scene_root[];
extern u8 g_effect_root[];
extern u8 g_precam_effect_root[];
extern u8 g_camera_task[];
extern u8 g_scene_task[];
extern struct HeapMgr g_particle_heap_mgr;
extern P8PppCfg *g_particle_cfg;
extern u8 g_buf_start[];
extern u8 g_packet_buf[];

extern void ego_targets_init_battle(int);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
extern void ego_effect_start_task_reset_frame(void *);
extern void thors_hammer_camera_start(void *);

extern void _pppInitData(P8PppCfg *, void *);
extern void pppInitEnv(struct HeapMgr *, P8PppCfg *, void *, int);

int ego_effect_init_1m(int id)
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

    m[0] = g_scene_root;
    m[1] = 0;
    EgoCtrl_init(m);
    g_scene_root[0x1B] = 1;

    m[0] = g_precam_scene_root;
    m[1] = 0;
    EgoCtrl_init(m);
    g_precam_scene_root[0x1B] = 1;

    m[0] = g_effect_root;
    m[1] = 0;
    EgoCtrl_init(m);

    m[0] = g_precam_effect_root;
    m[1] = 0;
    EgoCtrl_init(m);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_buf_start, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    ego_effect_start_task_reset_frame(g_scene_task);
    thors_hammer_camera_start(g_camera_task);
    return 0;
}
