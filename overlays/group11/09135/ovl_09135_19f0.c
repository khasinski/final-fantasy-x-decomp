#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "externs.h"
extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void fn_ovl_2310(void *);
extern void fn_ovl_7068(void *);
extern void EgoChrAng_init(void *);
extern void fn_ovl_7710(void *);
extern void fn_ovl_9308(void *);
extern void firaga_uw_start(void *);

extern void *g_ovl_p4c;
extern T6_PrOps g_ovl_dat_0050;
extern u8 g_ovl_obj_8b8[];
extern u8 g_ovl_obj_900[];
extern u8 g_ovl_obj_940[];
extern u8 g_ovl_obj_980[];
extern u8 g_ovl_dat_09d0[];
extern u8 g_ovl_dat_0cf0[];
extern HeapMgr g_ovl_mgr;
extern HeapCfg *g_ovl_res;
extern u8 g_ovl_buf_ba[];
extern u8 g_ovl_buf_ca[];

int firaga_uw_init(void) {
    void *m0[10];
    void *m1;
    void **m16;
    u8 b;

    ego_targets_init_battle();
    g_ovl_p4c = g_ovl_buf_ca;
    m1 = g_ovl_dat_08a0;
    EgoTaskTag_init(&m1);

    m0[0] = g_ovl_obj_8b8;
    m0[1] = 0;
    fn_ovl_2310(m0);
    g_ovl_obj_8b8[27] = 1;

    m0[0] = g_ovl_dat_08d8;
    m0[1] = 0;
    fn_ovl_2310(m0);

    m0[0] = g_ovl_obj_900;
    m0[1] = g_ovl_obj_8b8;
    fn_ovl_7068(m0);

    m0[0] = g_ovl_obj_940;
    m0[1] = g_ovl_obj_8b8;
    EgoChrAng_init(m0);

    m0[0] = g_ovl_obj_980;
    m0[1] = g_ovl_obj_8b8;
    fn_ovl_7710(m0);

    b = g_ovl_b4f0;
    g_ovl_obj_900[48] = b;
    g_ovl_obj_940[52] = b;
    g_ovl_obj_980[64] = b;
    m16 = m0 + 4;
    m16[0] = g_ovl_dat_09d0;
    m16[1] = g_ovl_obj_8b8;
    m16[2] = g_ovl_dat_0690;
    m16[3] = g_ovl_obj_900;
    m16[4] = g_ovl_obj_940;
    m16[5] = g_ovl_obj_980;
    fn_ovl_9308(m16);

    op_oef2_set2(g_ovl_p4d8);
    g_ovl_res = P8ParticleConfig(g_ovl_p4d8, 1);
    _pppInitData(g_ovl_res, &g_ovl_dat_0050);
    pppInitEnv(&g_ovl_mgr, g_ovl_res, g_ovl_buf_ba, 0x100000);
    op_oef2_tex_clut_cue_multi(g_ovl_p4d8, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_ovl_p4d8, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_ovl_p4d8, 6, 1), 0, 2);
    firaga_uw_start(g_ovl_dat_0cf0);
    return 0;
}
