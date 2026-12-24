#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern void *g_packet_buf_start;
extern u8 g_packet_buf[];
extern u8 g_work_mem[];
extern u8 g_task_tag[];
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern T6_PrOps g_particle_prop_ops;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_scene_task[];

extern void ego_targets_init_battle(int);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
extern void ego_effect_start_task(void *);

static __inline__ void call_f608(void *a) { void *m[1]; m[0] = a; EgoTaskTag_init(m); }
static __inline__ void call_55b8(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; EgoCtrl_init(m); }

int blast_punch_init(int id)
{
    HeapCfg *v0;

    ego_targets_init_battle(id);
    g_packet_buf_start = g_packet_buf;
    call_f608(g_task_tag);
    call_55b8(g_scene_root, 0);
    g_scene_root[0x1B] = 1;
    call_55b8(g_effect_root, 0);
    op_oef2_set2(g_effect_oef2);
    v0 = P8ParticleConfig(g_effect_oef2, 0);
    g_particle_cfg = v0;
    _pppInitData(v0, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x00100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, OEF2_TABLE_SOUNDS, 2), 0, 2);
    ego_effect_start_task(g_scene_task);
    return 0;
}
