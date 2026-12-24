/* Group 11 effect 09614 (summon of Dark Ixion): start of the effect. */
#include "p8_particle_setup.h"
#include "../../ego_init.h"

#include "ovl_resident.h"

/* The particles of random_particle_update.inc.c (Particle there). */
typedef struct DebrisParticle {
    float velocity[4];
    float acceleration[4];
    u16 age;
    u8 state;                   /* 0x22 0: free */
    u8 pad23;
    int spin[3];
} DebrisParticle;

extern u8 g_refract_cache_and_packet_mem[];
extern void *g_packet_buf_start;
extern void *g_refract_cache_start;
extern EgoTaskTag g_precam_task_tag;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_precam_scene_root;
extern EgoNode g_effect_root;
extern EgoNode g_precam_effect_root;
extern struct Oef2Hdr *g_effect_oef2;
extern u8 g_particle_prop_ops[];
extern P8PppCfg *g_particle_cfg;
extern struct HeapMgr g_particle_heap_mgr;
extern u8 g_work_mem[];
extern void *g_debris_particle_callbacks[];
extern DebrisParticle g_debris_particles[];
extern u8 g_debris_particle_ids[];
extern u8 ego_random_debris_particle_step[];
extern int g_caster_id;
extern u8 g_scene_task[];
extern u8 g_camera_task[];

extern void ego_targets_init_battle(void);
extern void _pppInitData(P8PppCfg *, void *);
extern void pppInitEnv(struct HeapMgr *, P8PppCfg *, void *, int);
extern int MsSetChrVisibleAppear(int, int);
extern void ego_effect_start_task_reset_frame(void *);
extern void ixion_summon_camera_start(void *);

int dark_ixion_summon_init(void)
{
    int i;

    ego_targets_init_battle();

    g_refract_cache_start = g_refract_cache_and_packet_mem;
    g_packet_buf_start = g_refract_cache_and_packet_mem + 0x5190;

    ego_task_tag_init(&g_precam_task_tag);
    ego_task_tag_init(&g_task_tag);

    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.b1B = 1;
    ego_ctrl_init(&g_precam_scene_root, 0);
    g_precam_scene_root.b1B = 1;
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
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, 6, 5), 0, 2);

    MsSetChrVisibleAppear(g_caster_id, 1);
    MsSetChrVisible(g_caster_id, 0);
    ego_effect_start_task_reset_frame(g_scene_task);
    ixion_summon_camera_start(g_camera_task);
    Ch_DrawSetSituation(MsGetChrHandle(g_caster_id), 255);

    return 0;
}
