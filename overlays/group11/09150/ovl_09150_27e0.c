#include "common.h"
#include "ffx/oef2.h"

#include "ovl_resident.h"
typedef struct {
    void *p0;
    int w4;
} Arg35F0;

typedef struct {
    u8 pad00[0x1B];
    u8 b1B;
} ObjAE8;

extern void *g_packet_buf_start;
extern void *g_effect_oef2;
extern u8 g_task_tag[];
extern ObjAE8 g_scene_root;
extern u8 g_effect_root[];
extern u8 g_particle_prop_ops[];
extern u8 g_scene_task[];
extern void *g_particle_cfg;
extern u8 g_particle_heap_mgr[];
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(Arg35F0 *);
extern void _pppInitData(void *, void *);
extern void pppInitEnv(void *, void *, void *, int);
extern void ego_effect_start_task(void *);

int ultima_init(void)
{
    Arg35F0 arg;
    void *p;

    ego_targets_init_battle();
    g_packet_buf_start = g_packet_buf;
    p = g_task_tag;
    EgoTaskTag_init(&p);
    arg.p0 = &g_scene_root;
    arg.w4 = 0;
    EgoCtrl_init(&arg);
    g_scene_root.b1B = 1;
    arg.p0 = g_effect_root;
    arg.w4 = 0;
    EgoCtrl_init(&arg);
    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, 8, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x00100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, 6, 3), 0, 2);
    ego_effect_start_task(g_scene_task);
    op_et_notice3_origin_off();
    return 0;
}
