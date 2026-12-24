#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern void *g_effect_oef2;
extern u8 g_task_tag;
extern u8 g_scene_root[0x20];
extern u8 g_effect_root;
extern u8 g_tidus_fall_task;
extern u8 g_scene_task;
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_work_mem;
extern u8 g_packet_buf;

extern void ego_targets_init_simple(void);
extern void geosgano_collapse_debris_start(void *);
extern void geosgano_collapse_scene_task(void *);
extern void EgoCtrl_init(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_init(void *);
extern void EgoTaskTag_push_back(void *);

typedef struct {
    u8 pad00[0x18];
    int f18;
    float f1C;
    float f20;
    int pad24;
    int f28;
} OvlB_09418_01b045a0;

void geosgano_collapse_scene_start(OvlB_09418_01b045a0 *a0) {
    struct {
        void *p00;
        void *p04;
        void *p08;
    } arg0;

    arg0.p00 = a0;
    arg0.p04 = (void *)geosgano_collapse_scene_task;
    arg0.p08 = a0;
    EgoTask_init(&arg0);

    arg0.p00 = &g_task_tag;
    arg0.p04 = a0;
    EgoTaskTag_push_back(&arg0);

    a0->f18 = 0;
    a0->f1C = a0->f20 = 0.0f;
    a0->f28 = 0;
}

int geosgano_collapse_init(void) {
    struct {
        void *p00;
        int p04;
        int pad08;
        int pad0C;
    } arg0;
    void *tmp10;

    ego_targets_init_simple();
    g_packet_buf_start = &g_packet_buf;
    tmp10 = &g_task_tag;
    EgoTaskTag_init(&tmp10);

    arg0.p00 = g_scene_root;
    arg0.p04 = 0;
    EgoCtrl_init(&arg0);

    g_scene_root[0x1B] = 1;

    arg0.p00 = &g_effect_root;
    arg0.p04 = 0;
    EgoCtrl_init(&arg0);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, &g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    geosgano_collapse_debris_start(&g_tidus_fall_task);
    geosgano_collapse_scene_start((OvlB_09418_01b045a0 *)&g_scene_task);
    return 0;
}
