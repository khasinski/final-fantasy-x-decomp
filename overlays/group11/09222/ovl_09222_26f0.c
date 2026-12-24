/* Effect 09222 (Seed Cannon): the start entry of the overlay. It builds the transforms of the caster and its target,
 * turns the caster to the target, loads the particles, textures and sounds, and starts the scene task. That task
 * fires one shot 0.85 seconds into the caster's motion. The seed flies in an arc to the target, bounces off, and
 * applies the damage when it hits. */
#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "transform_node_init.h"

#include "ovl_resident.h"
typedef struct {
    void *p00;
    void *p04;
    s32 w08;
    u8 b0C;
    u8 pad[3];
} Msg3FE8;

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_id;
extern u8 g_target_ids;
extern u8 g_root_mat[];
extern u8 g_task_tag[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern u8 g_caster_pos[];
extern u8 g_caster_ang[];
extern u8 g_caster_scale[];
extern u8 g_caster_mat[];
extern SceneVectorNode g_target_pos;
extern u8 g_target_ang[];
extern u8 g_target_scale[];
extern u8 g_target_mat[];
extern SceneVectorNode g_hit_effect_scale;
extern u8 g_ego_chrs[];
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

extern int MsSetChrRot(s32, float);
struct Oef2Hdr;

extern void ego_targets_init_battle(int);
extern void seed_cannon_init_stub_1(void);
extern void seed_cannon_init_stub_2(void);
extern void ego_effect_start_task_clear_frame(void);
extern void EgoCtrl_init(void *);
extern void EgoChr_get_optpos17_thunk(void *);
extern void EgoChr_init(void *);
extern void EgoVec_init(void *);
extern void EgoChrPos_init(void *);
extern void EgoChrScl_init(void *);
extern void EgoChrAng_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoTaskTag_init(void *);
extern float ego_vec_angle_xz(float *);

int seed_cannon_init(int id)
{
    union {
        void *p[6];
        Msg3FE8 m3fe8;
        float v0[4];
        struct {
            u32 pad[4];
            union {
                void *p[6];
                float v1[4];
            } u10;
        } s10;
        struct {
            u32 pad[8];
            void *p[2];
        } s20;
        struct {
            u32 pad[12];
            void *p[1];
        } s30;
    } u;
    u8 *ca0;

    ego_targets_init_battle(id);

    g_packet_buf_start = g_packet_buf;

    u.s30.p[0] = g_task_tag;
    EgoTaskTag_init(u.s30.p);

    u.p[0] = g_scene_root;
    u.p[1] = 0;
    EgoCtrl_init(&u);

    g_scene_root[0x1B] = 1;

    u.p[0] = g_effect_root;
    u.p[1] = 0;
    EgoCtrl_init(&u);

    ca0 = g_ego_chrs;
    u.m3fe8.p00 = ca0;
    u.m3fe8.p04 = g_scene_root;
    u.m3fe8.w08 = g_caster_id;
    u.m3fe8.b0C = 0;
    EgoChr_init(&u);

    ca0 += 0xA0;
    u.m3fe8.p00 = ca0;
    u.m3fe8.p04 = g_scene_root;
    u.m3fe8.w08 = g_target_ids;
    u.m3fe8.b0C = 0;
    EgoChr_init(&u);

    u.p[0] = g_caster_pos;
    u.p[1] = g_scene_root;
    EgoChrPos_init(&u);

    u.p[0] = g_caster_ang;
    u.p[1] = g_scene_root;
    EgoChrAng_init(&u);

    u.p[0] = g_caster_scale;
    u.p[1] = g_scene_root;
    EgoChrScl_init(&u);

    g_caster_pos[0x30] = (u8)g_caster_id;
    g_caster_ang[0x34] = (u8)g_caster_id;
    g_caster_scale[0x40] = (u8)g_caster_id;

    {
        void **p1 = u.s10.u10.p;
        p1[0] = g_caster_mat;
        p1[1] = g_scene_root;
        p1[2] = g_root_mat;
        p1[3] = g_caster_pos;
        p1[4] = g_caster_ang;
        p1[5] = g_caster_scale;
        EgoStdMat_init(p1);
    }

    u.p[0] = &g_target_pos;
    u.p[1] = g_scene_root;
    EgoVec_init(&u);

    u.p[0] = ca0;
    u.p[1] = g_target_pos.vector;
    EgoChr_get_optpos17_thunk(&u);

    g_target_pos.vector[3] = 1.0f;

    u.p[0] = g_target_ang;
    u.p[1] = g_scene_root;
    EgoChrAng_init(&u);

    u.p[0] = g_target_scale;
    u.p[1] = g_scene_root;
    EgoChrScl_init(&u);

    g_target_ang[0x34] = g_target_ids;
    g_target_scale[0x40] = g_target_ids;

    u.p[0] = g_target_mat;
    u.p[1] = g_scene_root;
    u.p[2] = g_root_mat;
    u.p[3] = &g_target_pos;
    u.p[4] = g_target_ang;
    u.p[5] = g_target_scale;
    EgoStdMat_init(&u);

    MsGetChrPos(g_caster_id, u.v0);
    MsGetChrPos(g_target_ids, u.s10.u10.v1);
    sceVu0SubVector(u.v0, u.s10.u10.v1, u.v0);
    {
        float ang = ego_vec_angle_xz(u.v0);
        MsSetChrRot(g_caster_id, ang);
    }

    {
        void **p2 = u.s20.p;
        SceneVectorNode *c70 = &g_hit_effect_scale;
        p2[1] = g_scene_root;
        p2[0] = c70;
        EgoVec_init(p2);

        c70->vector[0] = 1.0f;
        c70->vector[1] = 1.0f;
        c70->vector[2] = 1.0f;
        c70->vector[3] = 0.8f;
    }

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, OEF2_TABLE_SOUNDS, 2), 0, 2);
    seed_cannon_init_stub_1();
    seed_cannon_init_stub_2();
    ego_effect_start_task_clear_frame();
    return 0;
}
