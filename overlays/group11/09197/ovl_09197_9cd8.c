#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x1B];
    u8 b1B;
} Node9CD8;

typedef struct {
    void *p00;
    void *p04;
} PairPtr;

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern void *g_effect_oef2;
extern u8 g_task_tag[];
extern Node9CD8 g_scene_root;
extern Node9CD8 g_effect_root;
extern u8 g_scene_task[];
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

extern void ego_targets_init_battle(void);
extern void ego_group_effect_start(void *);
extern void EgoCtrl_init(PairPtr *);
extern void EgoTaskTag_init(void **);

int pain_init(void)
{
    PairPtr pair;
    void *p10;

    ego_targets_init_battle();
    g_packet_buf_start = g_packet_buf;
    p10 = g_task_tag;
    EgoTaskTag_init(&p10);

    pair.p00 = &g_scene_root;
    pair.p04 = 0;
    EgoCtrl_init(&pair);
    g_scene_root.b1B = 1;

    pair.p00 = &g_effect_root;
    pair.p04 = 0;
    EgoCtrl_init(&pair);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 1);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, 6, 2), 0, 2);
    ego_group_effect_start(g_scene_task);
    return 0;
}
