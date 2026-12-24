#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
extern void *g_packet_buf_start;
extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_id;
extern T6_PrOps g_particle_prop_ops;
extern u8 g_debris_particle_callbacks[];
extern u8 g_debris_particle_ids[];
extern u8 g_precam_task_tag[];
extern u8 g_task_tag[];
extern u8 g_scene_root[];
extern u8 g_precam_scene_root[];
extern u8 g_effect_root[];
extern u8 g_precam_effect_root[];
extern u8 g_camera_task[];
extern u8 g_scene_task[];
extern u8 ego_random_debris_particle_step[];
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_debris_particles[];
extern void *g_refract_cache_start;
extern u8 g_work_mem[];
extern u8 g_refract_cache_and_packet_mem[];

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
struct Oef2Hdr;
extern int MsSetChrVisibleAppear(s32, s32);
extern void ego_effect_start_task_reset_frame(void *);
extern void aerospark_uw_camera_start(void *);

typedef struct {
    void *p0;
    void *p4;
} Msg2_09641_cdb8;

s32 aerospark_uw_init(void) {
    Msg2_09641_cdb8 msg;
    void *sp10;
    void *sp14;
    s32 i;
    u8 *p;

    ego_targets_init_battle();
    g_refract_cache_start = g_refract_cache_and_packet_mem;
    g_packet_buf_start = g_refract_cache_and_packet_mem + 0x5190;

    sp10 = g_precam_task_tag;
    EgoTaskTag_init(&sp10);
    sp14 = g_task_tag;
    EgoTaskTag_init(&sp14);

    msg.p0 = g_scene_root;
    msg.p4 = 0;
    EgoCtrl_init(&msg);
    g_scene_root[0x1B] = 1;

    msg.p0 = g_precam_scene_root;
    msg.p4 = 0;
    EgoCtrl_init(&msg);
    g_precam_scene_root[0x1B] = 1;

    msg.p0 = g_effect_root;
    msg.p4 = 0;
    EgoCtrl_init(&msg);

    msg.p0 = g_precam_effect_root;
    msg.p4 = 0;
    EgoCtrl_init(&msg);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);

    for (i = 0x56; i >= 0; i--) {
        void **tbl = (void **)g_debris_particle_callbacks;
        g_debris_particles[i * 0x30 + 0x22] = 0;
        tbl[g_debris_particle_ids[i]] = ego_random_debris_particle_step;
    }

    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 9, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 0x3E8, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, 6, 2), 0, 2);
    MsSetChrVisibleAppear(g_caster_id, 1);
    MsSetChrVisible(g_caster_id, 0);
    ego_effect_start_task_reset_frame(g_scene_task);
    aerospark_uw_camera_start(g_camera_task);

    return 0;
}
