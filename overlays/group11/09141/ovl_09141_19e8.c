#include "p8_particle_setup.h"
#include "particle_runtime.h"
/* EE Battle-Effect Overlay: group 0x11, file 09141 (shared by 8 P6 overlays)
 * .text: 0x01B019E8..0x01B01BC4 (1 function, 476B).
 */
#include "p6_overlay.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x1B];
    u8 b1B;             /* 0x1B */
} Ovl9141S0_09141_19e8;

typedef struct {
    u8 pad00[0x30];
    u8 b30;             /* 0x30 */
} Ovl9141S3_09141_19e8;

typedef struct {
    u8 pad00[0x34];
    u8 b34;             /* 0x34 */
} Ovl9141S2_09141_19e8;

typedef struct {
    u8 pad00[0x40];
    u8 b40;             /* 0x40 */
} Ovl9141S1_09141_19e8;

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern Ovl9141S0_09141_19e8 g_scene_root;
extern Ovl9141S3_09141_19e8 g_target_pos;
extern Ovl9141S2_09141_19e8 g_target_ang;
extern Ovl9141S1_09141_19e8 g_target_scale;
extern u8 g_target_mat[];
extern u8 g_scene_task[];
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
extern void EgoChrPos_init(void *);
extern void EgoChrAng_init(void *);
extern void EgoChrScl_init(void *);
extern void EgoStdMat_init(void *);
extern void ego_effect_start_task(void *);

static __inline__ void call_c760(void *a0)
{
    void *m[1];
    m[0] = a0;
    EgoTaskTag_init(m);
}

static __inline__ void call_9300(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    void *m[6];
    m[0] = a0;
    m[1] = a1;
    m[2] = a2;
    m[3] = a3;
    m[4] = a4;
    m[5] = a5;
    EgoStdMat_init(m);
}

int ego_effect_init_with_stream(void)
{
    void *m0[2];
    u8 b;

    ego_targets_init_battle();
    g_packet_buf_start = g_packet_buf;

    call_c760(g_task_tag);

    m0[0] = &g_scene_root;
    m0[1] = 0;
    EgoCtrl_init(m0);
    g_scene_root.b1B = 1;

    m0[0] = g_effect_root;
    m0[1] = 0;
    EgoCtrl_init(m0);

    m0[0] = &g_target_pos;
    m0[1] = &g_scene_root;
    EgoChrPos_init(m0);

    m0[0] = &g_target_ang;
    m0[1] = &g_scene_root;
    EgoChrAng_init(m0);

    m0[0] = &g_target_scale;
    m0[1] = &g_scene_root;
    EgoChrScl_init(m0);

    b = g_target_ids;
    g_target_pos.b30 = b;
    g_target_ang.b34 = b;
    g_target_scale.b40 = b;

    call_9300(g_target_mat, &g_scene_root, g_root_mat, &g_target_pos, &g_target_ang, &g_target_scale);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x200000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, OEF2_TABLE_SOUNDS, 1), 0, 2);
    ego_effect_start_task(g_scene_task);
    return 0;
}
