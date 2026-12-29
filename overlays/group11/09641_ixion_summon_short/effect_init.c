#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
#include "common.h"

#include "scene_tasks.h"
#include "group11/09114_ixion_summon/debris_particle.h"
#include "shared/battle/resident_api.h"
#include "ffx/oef2.h"
extern void *g_packet_buf_start;
extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_id;
extern T6_PrOps g_particle_prop_ops;
extern void (*g_debris_particle_callbacks[])(void *);
extern u8 g_debris_particle_ids[];
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_precam_scene_root;
extern EgoNode g_effect_root;
extern EgoNode g_precam_effect_root;
extern SceneWork g_scene_task;
extern void ego_random_debris_particle_step(void *);
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern DebrisParticle g_debris_particles[87];
extern void *g_refract_cache_start;
extern u8 g_work_mem[];
extern u8 g_refract_cache_and_packet_mem[];

extern void ego_targets_init_battle(int id);
struct Oef2Hdr;
extern int MsSetChrVisibleAppear(s32, s32);
extern void ego_effect_start_task_reset_frame(SceneWork *);
extern void aerospark_uw_camera_start(CameraWork *);

s32 aerospark_uw_init(int effect_id) {
    s32 i;

    ego_targets_init_battle(effect_id);
    g_refract_cache_start = g_refract_cache_and_packet_mem;
    g_packet_buf_start = g_refract_cache_and_packet_mem + 0x5190;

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
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);

    for (i = 86; i >= 0; i--) {
        g_debris_particles[i].state = 0;
        g_debris_particle_callbacks[g_debris_particle_ids[i]] = ego_random_debris_particle_step;
    }

    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 9, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 0x3E8, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, OEF2_TABLE_SOUNDS, 2), 0, 2);
    MsSetChrVisibleAppear(g_caster_id, 1);
    MsSetChrVisible(g_caster_id, 0);
    ego_effect_start_task_reset_frame(&g_scene_task);
    aerospark_uw_camera_start(&g_camera_task);

    return 0;
}
