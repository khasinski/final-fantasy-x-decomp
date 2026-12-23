#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
extern void ego_effect_start_task(void *);

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern void *g_effect_oef2;
extern int g_caster_id;
extern u8 g_target_ids;
extern u8 g_task_tag[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern u8 g_scene_task[];
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

int ultima_fury_init(void)
{
    void *msg[2];
    void *msg2;
    int out;
    HeapCfg *p;
    int r;

    ego_targets_init_battle();
    g_packet_buf_start = g_packet_buf;
    msg2 = g_task_tag;
    EgoTaskTag_init(&msg2);
    msg[0] = g_scene_root;
    msg[1] = 0;
    EgoCtrl_init(msg);
    g_scene_root[0x1B] = 1;
    msg[0] = g_effect_root;
    msg[1] = 0;
    EgoCtrl_init(msg);
    op_oef2_set2(g_effect_oef2);
    p = P8ParticleConfig(g_effect_oef2, 0);
    g_particle_cfg = p;
    _pppInitData(p, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    ego_effect_start_task(g_scene_task);
    r = MsGetDamageInfo(g_caster_id, g_target_ids, &out, &out, &out);
    MsEffectSetCameraBuf(0, (r - 1) * 85 + 292);
    op_et_notice3_origin_off();
    return 0;
}
