#include "shared/ego/character/targets_init.h"
#include "ixion_summon_scene.h"
#include "shared/particle/particle_config.h"
#include "debris_particle.h"
#include "shared/ego/task_and_control_init.h"
#include "common.h"
#include "ffx/op_timed.h"

#include "shared/battle/resident_api.h"
#include "ixion_summon_scene_globals.h"

extern u8 g_refract_cache_and_packet_mem[];
extern EgoNode g_effect_root;
extern struct Oef2Hdr *g_effect_oef2;
extern P8PppCfg *g_particle_cfg;
extern u8 g_particle_prop_ops[];
extern struct HeapMgr g_particle_heap_mgr;
extern u8 g_work_mem[];
extern DebrisParticle g_debris_particles[87];
extern void *g_debris_particle_callbacks[];
extern u8 g_debris_particle_ids[];
extern u8 ego_random_debris_particle_step[];
extern int g_caster_id;
extern IxionAction g_scene_task;
extern void ixion_summon_update(void *first, void *second);
extern int g_before_wot_hook_id;

extern void _pppInitData(P8PppCfg *, void *);
extern void pppInitEnv(struct HeapMgr *, P8PppCfg *, void *, int);
extern int MsSetChrVisibleAppear(int, int);

int ixion_summon_init(int id)
{
    u8 pad00[0x10];
    int i;
    (void)pad00;

    ego_targets_init_battle(id);
    {
        u8 *p = g_refract_cache_and_packet_mem;
        g_refract_cache_start = p;
        g_packet_buf_start = p + 0x5190;
    }
    op_wot_triger(1);

    ego_task_tag_init(&g_precam_task_tag);
    ego_task_tag_init(&g_task_tag);

    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.pausable = 1;

    ego_ctrl_init(&g_precam_scene_root, 0);
    g_precam_scene_root.pausable = 1;

    ego_ctrl_init(&g_effect_root, 0);
    ego_ctrl_init(&g_precam_effect_root, 0);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);

    for (i = 86; i >= 0; i--) {
        g_debris_particles[i].state = 0;
        g_debris_particle_callbacks[g_debris_particle_ids[i]] = ego_random_debris_particle_step;
    }

    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 9, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, OEF2_TABLE_SOUNDS, 5), 0, 2);
    MsSetChrVisibleAppear(g_caster_id, 1);
    MsSetChrVisible(g_caster_id, 0);
    ixion_summon_scene_start(&g_scene_task);
    ixion_summon_camera_start(&g_ixion_scene.camera);
    Ch_DrawSetSituation(MsGetChrHandle(g_caster_id), 255);
    g_before_wot_hook_id = op_func_before_wot_set(ixion_summon_update, 0, 0, 0);
    return 0;
}
