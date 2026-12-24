#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
typedef struct {
    void *a;
    void *b;
} PairArg;

typedef struct {
    u8 pad00[0x1B];
    u8 flag1B;
} Node1B;

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern void *g_effect_oef2;
extern u8 g_task_tag;
extern Node1B g_scene_root;
extern u8 g_effect_root;
extern u8 g_scene_task;
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_work_mem;
extern u8 g_packet_buf;

extern void ego_targets_init_battle(void);
extern void holy_scene_start(void *);
extern void EgoCtrl_init(PairArg *);
extern void EgoTaskTag_init(void **);

int holy_init(void)
{
    PairArg p;
    void *arg10;

    ego_targets_init_battle();
    g_packet_buf_start = &g_packet_buf;
    arg10 = &g_task_tag;
    EgoTaskTag_init(&arg10);
    p.a = &g_scene_root;
    p.b = 0;
    EgoCtrl_init(&p);
    g_scene_root.flag1B = 1;
    p.a = &g_effect_root;
    p.b = 0;
    EgoCtrl_init(&p);
    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, &g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    holy_scene_start(&g_scene_task);
    op_et_notice3_origin_off();
    return 0;
}
