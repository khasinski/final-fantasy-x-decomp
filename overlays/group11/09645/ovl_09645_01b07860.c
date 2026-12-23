#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "p6_overlay.h"
#include "common.h"
#include "externs.h"

typedef struct Ovl09645FlagObj {
    u8 pad00[0x1B];
    u8 b1B;
} Ovl09645FlagObj;

typedef struct Ovl09645VecObj {
    u8 pad00[0x20];
    union {
        float f[4];
        s32 w[4];
        u_long128 q;
    } v20_09645_01b07860;
} Ovl09645VecObj;

typedef struct Ovl09645Node {
    u8 pad00[0x14C];
    u8 b14C;
} Ovl09645Node;

typedef struct MsgA758 {
    void *a;
    void *b;
    s32 c;
    u8 d;
    u8 pad[3];
} MsgA758;

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern struct Oef2Hdr *g_effect_oef2;
extern struct Oef2Hdr *g_sound_oef2;
extern u8 g_target_ids;
extern Ovl09645FlagObj g_scene_root;
extern Ovl09645FlagObj g_precam_scene_root;
extern u8 g_precam_effect_root[];
extern union {
    float f[4];
    u_long128 q;
} g_caster_btl_pos;
extern Ovl09645VecObj g_above_caster_pos;
extern Ovl09645VecObj g_scene_origin_pos;
extern u8 g_scene_origin_pos_mat[];
extern Ovl09645VecObj g_scene_origin_rot;
extern u8 g_scene_origin_mat[];
extern u8 g_anima_pos[];
extern Ovl09645VecObj g_anima_pos_offset;
extern Ovl09645VecObj g_anima_scale;
extern Ovl09645VecObj g_anima_rot;
extern Ovl09645Node g_anima_mat;
extern Ovl09645VecObj g_caster_scale;
extern Ovl09645VecObj g_caster_pos;
extern Ovl09645VecObj g_caster_rot;
extern Ovl09645Node g_caster_mat;
extern Ovl09645VecObj g_target_scale;
extern Ovl09645VecObj g_target_pos;
extern Ovl09645VecObj g_target_rot;
extern Ovl09645Node g_target_mat;
extern u8 g_camera_task[];
extern u8 g_scene_work[];
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

void ChN_ReadSystemMGRPstart(s32, s32);
void Ch_DataRead(s32);
void Sg_AccSetClear(s32, s32, s32, s32);
struct Chr;
struct Chr *MsGetChrHandle(s32);
void MsGetChrScale(s32, void *);
int MsGetChrDir(s32, float *);
s32 MsGetChrBtlPos(int, float *);
void MsBattleSpecialCameraPause(s32);
s32 op_oef2_stream_cue(void *, s32, s32);
extern int op_oef2_sound_cue_multi(struct Oef2Hdr *, u16, u16, int);
void op_oef2_set2(struct Oef2Hdr *);
struct Oef2Hdr;
int op_oef2_tex_clut_cue_multi(struct Oef2Hdr *p, u16 start, u16 end, int mask);
void sceVu0CopyVector(void *, void *);

void ego_targets_init_battle(void);
void unused_anima_summon_camera_start(void *);
void unused_anima_summon_scene_start(void *);
void EgoCtrl_init(void *);
void EgoChr_init(void *);
void EgoVec_init(void *);
void EgoBonePos_init(void *);
void EgoSumVec_init(void *);
void EgoIVec_init(void *);
void EgoStdMat_init(void *);
void EgoTaskTag_init(void *);

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL4(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d) { void *m[4]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; name(m); }

DEF_CALL1(EgoTaskTag_init)
DEF_CALL2(EgoCtrl_init)
DEF_CALL2(EgoVec_init)
DEF_CALL4(EgoBonePos_init)
DEF_CALL4(EgoSumVec_init)
DEF_CALL2(EgoIVec_init)

/* EgoStdMat_init is this overlay's EgoStdMat_init. */
static __inline__ void call_EgoStdMat_init(void *mat, void *ringParent, void *parent, void *position, void *rotation, void *scale)
{
    EgoStdMatInit m;
    m.obj = mat;
    m.ringParent = ringParent;
    m.parent = parent;
    m.n0 = position;
    m.n1 = rotation;
    m.n2 = scale;
    EgoStdMat_init(&m);
}

static __inline__ void call_EgoChr_init(void *a, void *b, s32 c, u8 d)
{
    MsgA758 m;
    m.b = b;
    m.d = d;
    m.c = c;
    m.a = a;
    EgoChr_init(&m);
}

s32 unused_anima_summon_init(void)
{
    float f38;

    ego_targets_init_battle();
    g_packet_buf_start = g_packet_buf;
    op_oef2_set2(g_effect_oef2);
    op_oef2_set2(g_sound_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 0xB, 2);
    op_oef2_sound_cue_multi(g_sound_oef2, 0, 0x3E8, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_sound_oef2, 6, 1), 0, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_sound_oef2, 6, 2), 1, 2);

    call_EgoTaskTag_init(g_precam_task_tag);
    call_EgoTaskTag_init(g_task_tag);

    call_EgoCtrl_init(&g_scene_root, 0);
    g_scene_root.b1B = 1;
    call_EgoCtrl_init(&g_precam_scene_root, 0);
    g_precam_scene_root.b1B = 1;
    call_EgoCtrl_init(g_effect_root, 0);
    call_EgoCtrl_init(g_precam_effect_root, 0);

    MsGetChrBtlPos(g_caster_id, g_caster_btl_pos.f);
    g_caster_btl_pos.f[3] = 1.0f;

    call_EgoVec_init(&g_above_caster_pos, &g_scene_root);
    sceVu0CopyVector(g_above_caster_pos.v20_09645_01b07860.f, &g_caster_btl_pos);
    g_above_caster_pos.v20_09645_01b07860.f[1] -= 600.0f;

    call_EgoVec_init(&g_scene_origin_pos, &g_scene_root);
    sceVu0CopyVector(g_scene_origin_pos.v20_09645_01b07860.f, &g_caster_btl_pos);

    call_EgoStdMat_init(g_scene_origin_pos_mat, &g_scene_root, g_root_mat, &g_scene_origin_pos, g_root_rot, g_ego_unit_scale);

    g_caster_chr = MsGetChrHandle(g_caster_id);

    call_EgoVec_init(&g_caster_pos, &g_scene_root);
    g_caster_pos.v20_09645_01b07860.q = g_caster_btl_pos.q;

    call_EgoVec_init(&g_caster_scale, &g_scene_root);
    MsGetChrScale(g_caster_id, g_caster_scale.v20_09645_01b07860.f);
    g_caster_scale.v20_09645_01b07860.f[3] = 0.001f;

    call_EgoIVec_init(&g_caster_rot, &g_scene_root);
    g_caster_rot.v20_09645_01b07860.w[0] = 0;
    MsGetChrDir(g_caster_id, &f38);
    g_caster_rot.v20_09645_01b07860.w[2] = 0;
    g_caster_rot.v20_09645_01b07860.w[1] = (s32)((4.712389f - f38) * 32768.0f / 3.1415927f);

    call_EgoStdMat_init(&g_caster_mat, &g_scene_root, g_root_mat, &g_caster_pos, &g_caster_rot, &g_caster_scale);
    g_caster_mat.b14C = 1;

    call_EgoBonePos_init(g_caster_bone_pos, &g_scene_root, g_caster_chr, (void *)0x6B);

    call_EgoIVec_init(&g_scene_origin_rot, &g_scene_root);
    {
        s32 x = g_caster_rot.v20_09645_01b07860.w[0];
        s32 y = g_caster_rot.v20_09645_01b07860.w[1];
        s32 z = g_caster_rot.v20_09645_01b07860.w[2];
        g_scene_origin_rot.v20_09645_01b07860.w[0] = x;
        g_scene_origin_rot.v20_09645_01b07860.w[1] = y;
        g_scene_origin_rot.v20_09645_01b07860.w[2] = z;
    }
    call_EgoStdMat_init(g_scene_origin_mat, &g_scene_root, g_root_mat, &g_scene_origin_pos, &g_scene_origin_rot, g_ego_unit_scale);

    g_target_chr = MsGetChrHandle(g_target_ids);
    call_EgoVec_init(&g_target_pos, &g_scene_root);
    g_target_pos.v20_09645_01b07860.f[3] = 1.0f;
    g_target_pos.v20_09645_01b07860.w[0] = 0;
    g_target_pos.v20_09645_01b07860.w[1] = 0;
    g_target_pos.v20_09645_01b07860.w[2] = 0;

    call_EgoVec_init(&g_target_scale, &g_scene_root);
    MsGetChrScale(g_target_ids, g_target_scale.v20_09645_01b07860.f);
    g_target_scale.v20_09645_01b07860.f[3] = 0.001f;

    call_EgoIVec_init(&g_target_rot, &g_scene_root);
    g_target_rot.v20_09645_01b07860.w[0] = 0;
    g_target_rot.v20_09645_01b07860.w[1] = 0;
    g_target_rot.v20_09645_01b07860.w[2] = 0;

    call_EgoStdMat_init(&g_target_mat, &g_scene_root, g_scene_origin_mat, &g_target_pos, &g_target_rot, &g_target_scale);
    g_target_mat.b14C = 1;

    ChN_ReadSystemMGRPstart(0x300F, 1);
    Ch_DataRead(0x300F);

    call_EgoIVec_init(&g_anima_rot, &g_scene_root);
    g_anima_rot.v20_09645_01b07860.w[0] = 0;
    g_anima_rot.v20_09645_01b07860.w[1] = 0;
    g_anima_rot.v20_09645_01b07860.w[2] = 0;

    call_EgoVec_init(&g_anima_scale, &g_scene_root);
    sceVu0CopyVector(g_anima_scale.v20_09645_01b07860.f, g_caster_scale.v20_09645_01b07860.f);
    g_anima_scale.v20_09645_01b07860.f[3] *= 4.0f;

    call_EgoVec_init(&g_anima_pos_offset, &g_scene_root);
    g_anima_pos_offset.v20_09645_01b07860.w[0] = 0;
    g_anima_pos_offset.v20_09645_01b07860.w[2] = 0;
    g_anima_pos_offset.v20_09645_01b07860.f[1] = g_caster_scale.v20_09645_01b07860.f[1] * -350.0f;
    g_anima_pos_offset.v20_09645_01b07860.w[3] = 0;

    call_EgoSumVec_init(g_anima_pos, &g_scene_root, &g_anima_pos_offset, &g_above_caster_pos);

    call_EgoStdMat_init(&g_anima_mat, &g_scene_root, g_root_mat, g_anima_pos, &g_anima_rot, &g_anima_scale);
    g_anima_mat.b14C = 1;

    MsBattleSpecialCameraPause(1);
    Sg_AccSetClear(1, 0, 0, 0);
    call_EgoChr_init(g_target_ego_chr, &g_scene_root, g_target_ids, 0);
    unused_anima_summon_scene_start(g_scene_work);
    unused_anima_summon_camera_start(g_camera_task);
    return 0;
}
