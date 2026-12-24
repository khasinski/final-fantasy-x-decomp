#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
extern u8 g_ground_omd_buf[];
extern u8 g_work_mem[];
extern T6_PrOps g_particle_prop_ops;
extern u8 g_task_tag[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern u8 g_scene_task[];
extern HeapMgr g_particle_heap_mgr;
extern void *g_packet_buf_start;
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern void *g_ground_omd;

void ego_targets_init_battle(int);
void EgoTaskTag_init(void *);
void EgoCtrl_init(void *);
void ego_effect_start_task(void *);

int heave_init(int id)
{
    struct {
        void *a;
        void *b;
        u8 pad08[8];
        void *c;
    } arg;

    u8 *base;

    ego_targets_init_battle(id);
    base = g_ground_omd_buf;
    g_ground_omd = base;
    g_packet_buf_start = base + 0x40000;
    arg.c = g_task_tag;
    EgoTaskTag_init(&arg.c);
    arg.b = 0;
    arg.a = g_scene_root;
    EgoCtrl_init(&arg);
    g_scene_root[0x1B] = 1;
    arg.a = g_effect_root;
    arg.b = 0;
    EgoCtrl_init(&arg);
    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 0x3E8, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 0x3E8, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, OEF2_TABLE_SOUNDS, 2), 0, 2);
    ego_effect_start_task(g_scene_task);
    return 0;
}
