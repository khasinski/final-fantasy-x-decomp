#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *msg);
extern void fn_ovl_26b0(void *msg);
extern void fire_burst_start(void *);

extern void *g_ovl_ptr_004c;
extern u8 g_ovl_buf_end[];
extern u8 g_ovl_dat_0750[];
extern u8 g_ovl_dat_0768[];
extern u8 g_ovl_dat_0788[];
extern void *g_ovl_p370;
extern HeapCfg *g_ovl_res;
extern T6_PrOps g_ovl_dat_0050;
extern HeapMgr g_ovl_mgr;
extern u8 g_ovl_buf[];
extern u8 g_ovl_eff[];

int ovl_09121_1e58(void) {
    void *m0[4];
    void *m16;
    HeapCfg *p;

    ego_targets_init_battle();

    g_ovl_ptr_004c = g_ovl_buf_end;
    m16 = g_ovl_dat_0750;
    EgoTaskTag_init(&m16);

    m0[0] = g_ovl_dat_0768;
    m0[1] = 0;
    fn_ovl_26b0(m0);
    g_ovl_dat_0768[27] = 1;

    m0[0] = g_ovl_dat_0788;
    m0[1] = 0;
    fn_ovl_26b0(m0);

    op_oef2_set2(g_ovl_p370);
    p = P8ParticleConfig(g_ovl_p370, 1);
    g_ovl_res = p;
    _pppInitData(p, &g_ovl_dat_0050);
    pppInitEnv(&g_ovl_mgr, g_ovl_res, g_ovl_buf, 0x200000);
    op_oef2_tex_clut_cue_multi(g_ovl_p370, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_ovl_p370, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_ovl_p370, 6, 1), 0, 2);
    fire_burst_start(g_ovl_eff);
    return 0;
}
