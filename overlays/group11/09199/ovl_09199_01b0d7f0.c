#include "p8_particle_setup.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern void *g_sym_004c;
extern u8 g_sym_0050[];
extern struct Oef2Hdr *g_sym_0848;
extern u8 g_node_0cf0[];
extern u8 g_node_0d10[];
extern u8 g_node_0d30[];
extern u8 g_node_0d50[];
extern u8 g_sym_9e40[];
extern u8 g_sym_9e80[];
extern struct HeapMgr g_sym_c130;
extern P8PppCfg *g_sym_c15c;
extern u8 g_buf_start[];
extern u8 g_buf_end[];

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void g_fn_0cf0(void *);
extern void ego_effect_start_task_reset_frame(void *);
extern void g_fn_bfa0(void *);

extern void _pppInitData(P8PppCfg *, void *);
extern void pppInitEnv(struct HeapMgr *, P8PppCfg *, void *, int);

int ego_effect_init_1m_no_mask4(void)
{
    void *m[4];
    void *p1;
    void *p2;

    ego_targets_init_battle();
    g_sym_004c = g_buf_end;
    p1 = g_sym_0cc0;
    EgoTaskTag_init(&p1);
    p2 = g_sym_0cd8;
    EgoTaskTag_init(&p2);

    m[0] = g_node_0cf0;
    m[1] = 0;
    g_fn_0cf0(m);
    g_node_0cf0[0x1B] = 1;

    m[0] = g_node_0d10;
    m[1] = 0;
    g_fn_0cf0(m);
    g_node_0d10[0x1B] = 1;

    m[0] = g_node_0d30;
    m[1] = 0;
    g_fn_0cf0(m);

    m[0] = g_node_0d50;
    m[1] = 0;
    g_fn_0cf0(m);

    op_oef2_set2(g_sym_0848);
    g_sym_c15c = P8ParticleConfig(g_sym_0848, 0);
    _pppInitData(g_sym_c15c, g_sym_0050);
    pppInitEnv(&g_sym_c130, g_sym_c15c, g_buf_start, 0x100000);
    op_oef2_tex_clut_cue_multi(g_sym_0848, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_sym_0848, 0, 1000, 2);
    ego_effect_start_task_reset_frame(g_sym_9e80);
    g_fn_bfa0(g_sym_9e40);
    yiSetDrawMask(yiGetDrawMask() & ~4);
    return 0;
}
