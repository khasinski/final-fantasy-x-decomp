/* Effect 09120 (Fire): loads the particle, texture and sound data and starts the scene. fire_burst_task
 * (ovl_09120_19f8.c) then shows four bursts of fire at random places around the first target, 0, 0.3, 0.35 and 0.5
 * seconds after the start. The third and the fourth burst deal the damage. The underwater version is 09121. */
#include "ego_targets_init.h"
#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "scene.h"

#include "ovl_resident.h"
#include "externs.h"
extern void EgoTaskTag_init(void *msg);
extern void EgoCtrl_init(void *msg);

extern void *g_packet_buf_start;
extern u8 g_packet_buf[];
extern HeapCfg *g_particle_cfg;
extern T6_PrOps g_particle_prop_ops;
extern HeapMgr g_ovl_mgr;
extern u8 g_ovl_buf[];
extern FireBurstScene g_scene_task;

int fire_init(int id) {
    void *m0[4];
    void *m16;
    HeapCfg *p;

    ego_targets_init_battle(id);

    g_packet_buf_start = g_packet_buf;
    m16 = g_task_tag;
    EgoTaskTag_init(&m16);

    m0[0] = g_scene_root;
    m0[1] = 0;
    EgoCtrl_init(m0);
    g_scene_root[27] = 1;

    m0[0] = g_effect_root;
    m0[1] = 0;
    EgoCtrl_init(m0);

    op_oef2_set2(g_effect_oef2);
    p = P8ParticleConfig(g_effect_oef2, 2);
    g_particle_cfg = p;
    _pppInitData(p, &g_particle_prop_ops);
    pppInitEnv(&g_ovl_mgr, g_particle_cfg, g_ovl_buf, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, OEF2_TABLE_SOUNDS, 1), 0, 2);
    fire_burst_start(&g_scene_task);
    return 0;
}
