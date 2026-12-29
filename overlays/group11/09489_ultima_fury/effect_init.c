#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
#include "blast.h"

#include "shared/battle/resident_api.h"
extern void ego_targets_init_battle(int);
extern void ego_effect_start_task(UltimaFuryScene *);

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern void *g_effect_oef2;
extern int g_caster_id;
extern u8 g_target_ids[];
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern UltimaFuryScene g_scene_task;
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

int ultima_fury_init(int effect_id)
{
    int out;
    HeapCfg *p;
    int r;

    ego_targets_init_battle(effect_id);
    g_packet_buf_start = g_packet_buf;
    ego_task_tag_init(&g_task_tag);
    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.pausable = 1;
    ego_ctrl_init(&g_effect_root, 0);
    op_oef2_set2(g_effect_oef2);
    p = P8ParticleConfig(g_effect_oef2, 0);
    g_particle_cfg = p;
    _pppInitData(p, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    ego_effect_start_task(&g_scene_task);
    r = MsGetDamageInfo(g_caster_id, g_target_ids[0], &out, &out, &out);
    MsEffectSetCameraBuf(0, (r - 1) * 85 + 292);
    op_et_notice3_origin_off();
    return 0;
}
