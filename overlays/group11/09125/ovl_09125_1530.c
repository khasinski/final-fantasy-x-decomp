#include "p8_particle_setup.h"
#include "particle_runtime.h"
/* EE Battle-Effect Overlay: group 0x11, file 09125 (shared by 9120..9125)
 * .text: 0x01B01530..0x01B01664 (1 function, 308B).
 */
#include "p6_overlay.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x1B];
    u8 b1B;             /* 0x1B */
} Ovl9125S0;

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern void *g_effect_oef2;
extern u8 g_task_tag[];
extern Ovl9125S0 g_scene_root;
extern u8 g_effect_root[];
extern u8 g_scene_task[];
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
extern void elemental_spell_ego_scene_init(void *);

static __inline__ void call_9f60(void *a0)
{
    void *m[1];
    m[0] = a0;
    EgoTaskTag_init(m);
}

int ego_effect_init_with_stream_1m(void)
{
    void *m0[2];

    ego_targets_init_battle();
    g_packet_buf_start = g_packet_buf;

    call_9f60(g_task_tag);

    m0[0] = &g_scene_root;
    m0[1] = 0;
    EgoCtrl_init(m0);
    g_scene_root.b1B = 1;

    m0[0] = g_effect_root;
    m0[1] = 0;
    EgoCtrl_init(m0);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, 6, 1), 0, 2);
    elemental_spell_ego_scene_init(g_scene_task);
    return 0;
}
