#include "p8_particle_setup.h"
#include "common.h"
#include "ffx/op_timed.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x22];
    u8 b22;
    u8 pad23[0x0D];
} EntryEB80;

extern u8 g_refract_cache_and_packet_mem[];
extern void *g_refract_cache_start;
extern void *g_packet_buf_start;
extern u8 g_task_tag[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern struct Oef2Hdr *g_effect_oef2;
extern P8PppCfg *g_particle_cfg;
extern u8 g_particle_prop_ops[];
extern struct HeapMgr g_sym_1b2eb50;
extern u8 g_work_mem[];
extern EntryEB80 g_debris_particles[87];
extern void *g_debris_particle_callbacks[];
extern u8 g_debris_particle_ids[];
extern u8 ego_random_debris_particle_step[];
extern int g_caster_id;
extern u8 g_scene_task[];
extern u8 g_camera_task[];
extern void ixion_summon_update(void *arg0, void *arg1);
extern int g_before_wot_hook_id;

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
extern void _pppInitData(P8PppCfg *, void *);
extern void pppInitEnv(struct HeapMgr *, P8PppCfg *, void *, int);
extern int MsSetChrVisibleAppear(int, int);
extern void ixion_summon_scene_start(void *);
extern void ixion_summon_camera_start(void *);

int ixion_summon_init(void)
{
    u8 pad00[0x10];
    void *m1[4];
    void *m2_0;
    void *m2_1;
    int i;
    (void)pad00;

    ego_targets_init_battle();
    {
        u8 *p = g_refract_cache_and_packet_mem;
        g_refract_cache_start = p;
        g_packet_buf_start = p + 0x5190;
    }
    op_wot_triger(1);

    m2_0 = g_precam_task_tag;
    EgoTaskTag_init(&m2_0);
    m2_1 = g_task_tag;
    EgoTaskTag_init(&m2_1);

    m1[0] = g_scene_root;
    m1[1] = 0;
    EgoCtrl_init(m1);
    g_scene_root[0x1B] = 1;

    m1[0] = g_sym_0f90;
    m1[1] = 0;
    EgoCtrl_init(m1);
    g_sym_0f90[0x1B] = 1;

    m1[0] = g_effect_root;
    m1[1] = 0;
    EgoCtrl_init(m1);

    m1[0] = g_precam_effect_root;
    m1[1] = 0;
    EgoCtrl_init(m1);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_sym_1b2eb50, g_particle_cfg, g_work_mem, 0x100000);

    for (i = 86; i >= 0; i--) {
        g_debris_particles[i].b22 = 0;
        g_debris_particle_callbacks[g_debris_particle_ids[i]] = ego_random_debris_particle_step;
    }

    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 9, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, 6, 5), 0, 2);
    MsSetChrVisibleAppear(g_caster_id, 1);
    MsSetChrVisible(g_caster_id, 0);
    ixion_summon_scene_start(g_scene_task);
    ixion_summon_camera_start(g_camera_task);
    Ch_DrawSetSituation(MsGetChrHandle(g_caster_id), 255);
    g_before_wot_hook_id = op_func_before_wot_set(ixion_summon_update, 0, 0, 0);
    return 0;
}
