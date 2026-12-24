#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "externs.h"
extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
extern void EgoChrPos_init(void *);
extern void EgoChrAng_init(void *);
extern void EgoChrScl_init(void *);
extern void EgoStdMat_init(void *);
extern void firaga_uw_start(void *);

extern void *g_ovl_p4c;
extern T6_PrOps g_particle_prop_ops;
extern u8 g_scene_root[];
extern u8 g_target_pos[];
extern u8 g_target_ang[];
extern u8 g_target_scale[];
extern u8 g_target_mat[];
extern u8 g_scene_task[];
extern HeapMgr g_ovl_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_ovl_buf_ba[];
extern u8 g_packet_buf[];

int firaga_uw_init(void) {
    void *m0[10];
    void *m1;
    void **m16;
    u8 b;

    ego_targets_init_battle();
    g_ovl_p4c = g_packet_buf;
    m1 = g_task_tag;
    EgoTaskTag_init(&m1);

    m0[0] = g_scene_root;
    m0[1] = 0;
    EgoCtrl_init(m0);
    g_scene_root[27] = 1;

    m0[0] = g_effect_root;
    m0[1] = 0;
    EgoCtrl_init(m0);

    m0[0] = g_target_pos;
    m0[1] = g_scene_root;
    EgoChrPos_init(m0);

    m0[0] = g_target_ang;
    m0[1] = g_scene_root;
    EgoChrAng_init(m0);

    m0[0] = g_target_scale;
    m0[1] = g_scene_root;
    EgoChrScl_init(m0);

    b = g_target_ids;
    g_target_pos[48] = b;
    g_target_ang[52] = b;
    g_target_scale[64] = b;
    m16 = m0 + 4;
    m16[0] = g_target_mat;
    m16[1] = g_scene_root;
    m16[2] = g_root_mat;
    m16[3] = g_target_pos;
    m16[4] = g_target_ang;
    m16[5] = g_target_scale;
    EgoStdMat_init(m16);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 1);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_ovl_mgr, g_particle_cfg, g_ovl_buf_ba, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, OEF2_TABLE_SOUNDS, 1), 0, 2);
    firaga_uw_start(g_scene_task);
    return 0;
}
