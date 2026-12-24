#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
extern void ego_targets_init_battle(int);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
extern void EgoChrPos_init(void *);
extern void EgoChrAng_init(void *);
extern void EgoChrScl_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoVec_init(void *);
extern void EgoIVec_init(void *);
extern float ego_vec_angle_xz(void *);
extern int MsSetChrRot(s32, float);
struct Oef2Hdr;
extern s32 MsGetDamageResult(s32, s32, void *, void *, void *);
extern void ego_effect_start_task_clear_frame(void);

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_effect_id;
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
extern u8 g_target_pos[];
extern u8 g_target_ang[];
extern u8 g_target_scale[];
extern u8 g_target_mat[];
extern u8 g_seed_scale[];
extern u8 g_seed_rot[];
extern u8 g_hit_effect_scale[];
extern u8 g_hit_effect_rot[];
extern float g_caster_yaw;
extern s32 g_attack_missed;
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_packet_buf[];
extern u8 g_work_mem[];

s32 seed_burst_init(int id) {
    union {
        Args6 p;
        struct {
            float v0[4];
            union {
                Args6 q;
                float v1[4];
            } u;
        } vecs;
    } arg;
    void *p0;
    s32 tmp;

    ego_targets_init_battle(id);
    g_packet_buf_start = g_packet_buf;
    p0 = g_task_tag;
    EgoTaskTag_init(&p0);

    arg.p.a = g_scene_root;
    arg.p.b = 0;
    EgoCtrl_init(&arg.p);
    g_scene_root[0x1B] = 1;

    arg.p.a = g_effect_root;
    arg.p.b = 0;
    EgoCtrl_init(&arg.p);

    arg.p.a = g_caster_pos;
    arg.p.b = g_scene_root;
    EgoChrPos_init(&arg.p);

    arg.p.a = g_caster_ang;
    arg.p.b = g_scene_root;
    EgoChrAng_init(&arg.p);

    arg.p.a = g_caster_scale;
    arg.p.b = g_scene_root;
    EgoChrScl_init(&arg.p);

    {
        Args6 *q = &arg.vecs.u.q;
        u8 id = (u8)g_caster_id;
        arg.vecs.u.q.a = g_caster_mat;
        q->f = g_caster_scale;
        g_caster_pos[0x30] = id;
        g_caster_ang[0x34] = id;
        q->d = g_caster_pos;
        q->e = g_caster_ang;
        g_caster_scale[0x40] = id;
        q->b = g_scene_root;
        q->c = g_root_mat;
        EgoStdMat_init(q);
    }

    arg.p.a = g_target_pos;
    arg.p.b = g_scene_root;
    EgoChrPos_init(&arg.p);

    arg.p.a = g_target_ang;
    arg.p.b = g_scene_root;
    EgoChrAng_init(&arg.p);

    arg.p.a = g_target_scale;
    arg.p.b = g_scene_root;
    EgoChrScl_init(&arg.p);

    {
        u8 id = g_target_ids;
        arg.p.c = g_root_mat;
        arg.p.f = g_target_scale;
        arg.p.a = g_target_mat;
        g_target_pos[0x30] = id;
        g_target_ang[0x34] = id;
        arg.p.d = g_target_pos;
        arg.p.e = g_target_ang;
        g_target_scale[0x40] = id;
        arg.p.b = g_scene_root;
        EgoStdMat_init(&arg.p);
    }

    arg.p.a = g_seed_scale;
    arg.p.b = g_scene_root;
    EgoVec_init(&arg.p);
    *(float *)(g_seed_scale + 0x20) = 1.0f;
    *(float *)(g_seed_scale + 0x24) = 1.0f;
    *(float *)(g_seed_scale + 0x28) = 1.0f;
    *(float *)(g_seed_scale + 0x2C) = 0.1f;

    arg.p.a = g_hit_effect_scale;
    arg.p.b = g_scene_root;
    EgoVec_init(&arg.p);
    *(float *)(g_hit_effect_scale + 0x20) = 1.0f;
    *(float *)(g_hit_effect_scale + 0x24) = 1.0f;
    *(float *)(g_hit_effect_scale + 0x28) = 1.0f;
    *(float *)(g_hit_effect_scale + 0x2C) = 0.6f;

    arg.p.a = g_seed_rot;
    arg.p.b = g_scene_root;
    EgoIVec_init(&arg.p);
    *(s32 *)(g_seed_rot + 0x20) = 0;
    *(s32 *)(g_seed_rot + 0x24) = 0;
    *(s32 *)(g_seed_rot + 0x28) = 0;

    {
        u8 id = g_target_ids;
        MsGetChrPos(g_caster_id, arg.vecs.v0);
        MsGetChrPos(id, arg.vecs.u.v1);
        sceVu0SubVector(arg.vecs.v0, arg.vecs.u.v1, arg.vecs.v0);
        g_caster_yaw = ego_vec_angle_xz(arg.vecs.v0);
        MsSetChrRot(g_caster_id, g_caster_yaw);
    }

    arg.p.a = g_hit_effect_rot;
    arg.p.b = g_scene_root;
    EgoIVec_init(&arg.p);
    *(s32 *)(g_hit_effect_rot + 0x28) = 0;
    *(s32 *)(g_hit_effect_rot + 0x20) = 0;
    *(s32 *)(g_hit_effect_rot + 0x24) = (s32)((4.712389f - g_caster_yaw) * 32768.0f / 3.1415927f);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x200000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    g_attack_missed = (MsGetDamageResult(g_effect_id, g_target_ids, &tmp, &tmp, &tmp) == 1);
    ego_effect_start_task_clear_frame();
    return 0;
}
