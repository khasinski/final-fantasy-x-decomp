#include "p8_particle_setup.h"
#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x22];
    u8 b22;
    u8 pad23[0x0D];
} SlotEB50;

extern u8 g_refract_cache_and_packet_mem[];
extern void *g_packet_buf_start;
extern void *g_refract_cache_start;
extern u8 g_precam_task_tag[];
extern u8 g_task_tag[];
extern u8 g_scene_root[];
extern u8 g_precam_scene_root[];
extern u8 g_effect_root[];
extern u8 g_precam_effect_root[];
extern struct Oef2Hdr *g_effect_oef2;
extern u8 g_particle_prop_ops[];
extern P8PppCfg *g_particle_cfg;
extern struct HeapMgr g_particle_heap_mgr;
extern u8 g_work_mem[];
extern void *g_debris_particle_callbacks[];
extern SlotEB50 g_debris_particles[];
extern u8 g_debris_particle_ids[];
extern u8 ego_random_debris_particle_step[];
extern int g_caster_id;
extern u8 g_scene_task[];
extern u8 g_camera_task[];

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
extern void _pppInitData(P8PppCfg *, void *);
extern void pppInitEnv(struct HeapMgr *, P8PppCfg *, void *, int);
extern int MsSetChrVisibleAppear(int, int);
extern void ego_effect_start_task_reset_frame(void *);
extern void ixion_summon_camera_start(void *);

int dark_ixion_summon_init(void)
{
    void *msg[4];
    void *p1;
    void *p2;
    int i;

    ego_targets_init_battle();

    g_refract_cache_start = g_refract_cache_and_packet_mem;
    g_packet_buf_start = g_refract_cache_and_packet_mem + 0x5190;

    p1 = g_precam_task_tag;
    EgoTaskTag_init(&p1);
    p2 = g_task_tag;
    EgoTaskTag_init(&p2);

    msg[0] = g_scene_root;
    msg[1] = 0;
    EgoCtrl_init(msg);
    g_scene_root[27] = 1;

    msg[0] = g_precam_scene_root;
    msg[1] = 0;
    EgoCtrl_init(msg);
    g_precam_scene_root[27] = 1;

    msg[0] = g_effect_root;
    msg[1] = 0;
    EgoCtrl_init(msg);

    msg[0] = g_precam_effect_root;
    msg[1] = 0;
    EgoCtrl_init(msg);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);

    for (i = 86; i >= 0; i--) {
        g_debris_particles[i].b22 = 0;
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
