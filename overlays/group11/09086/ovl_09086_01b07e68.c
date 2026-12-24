#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct Ovl09086FlagObj {
    u8 pad00[0x1B];
    u8 b1B;
} Ovl09086FlagObj;

typedef struct Ovl09086VecObj {
    u8 pad00[0x20];
    union {
        float f[4];
        s32 w[4];
        u_long128 q;
    } v20_09086_01b07e68;
} Ovl09086VecObj;

typedef struct Ovl09086Node_09086_01b07e68 {
    u8 pad00[0x14C];
    u8 b14C;
} Ovl09086Node_09086_01b07e68;

typedef struct Ovl09086Actor {
    u8 pad00[0x58];
    void *p58;
} Ovl09086Actor;

typedef struct MsgBB48_09086_01b07e68 {
    void *a;
    void *b;
    s32 c;
    u8 d;
    u8 pad[3];
} MsgBB48_09086_01b07e68;

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern struct Oef2Hdr *g_effect_oef2;
extern struct Oef2Hdr *g_model_se_oef2;
extern Ovl09086FlagObj D_01B00B20;
extern union {
    float f[4];
    u_long128 q;
} g_anima_start_pos;
extern Ovl09086VecObj g_above_anima_pos;
extern Ovl09086VecObj g_scene_origin_pos;
extern Ovl09086VecObj g_scene_origin_rot;
extern u8 g_scene_origin_mat[];
extern Ovl09086VecObj g_prop_pos_offset;
extern Ovl09086VecObj g_prop_scale;
extern Ovl09086VecObj g_prop_rot;
extern Ovl09086Node_09086_01b07e68 D_01B01FC0;
extern Ovl09086VecObj g_anima_scale;
extern Ovl09086VecObj g_anima_pos;
extern Ovl09086VecObj g_anima_rot;
extern Ovl09086Node_09086_01b07e68 g_anima_mat;
extern Ovl09086Actor g_ego_chrs;
extern u8 g_scene_work[];
extern u8 g_camera_task[];
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

struct Oef2Hdr;

void ego_targets_init_simple(void);
void anima_summon_event_camera_start(void *);
void anima_summon_event_scene_start(void *);
void EgoCtrl_init(void *);
void EgoChr_get_scale_thunk(void *);
void EgoChr_set_clip_thunk(void *);
int EgoChr_get_pos_thunk(void *);
void EgoChr_get_yaw16_thunk(void *);
void EgoChr_init(void *);
void func_01B0F5A0(void *);
void EgoBonePos_init(void *);
void EgoSumVec_init(void *);
void func_01B11310(void *);
void EgoStdMat_init(void *);
void EgoTaskTag_init(void *);

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL4(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d) { void *m[4]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; name(m); }
#define DEF_CALL6(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f; name(m); }

DEF_CALL1(EgoTaskTag_init)
DEF_CALL2(EgoCtrl_init)
DEF_CALL2(EgoChr_get_scale_thunk)
DEF_CALL2(EgoChr_set_clip_thunk)
DEF_CALL2(EgoChr_get_pos_thunk)
DEF_CALL2(EgoChr_get_yaw16_thunk)
DEF_CALL2(func_01B0F5A0)
DEF_CALL4(EgoBonePos_init)
DEF_CALL4(EgoSumVec_init)
DEF_CALL2(func_01B11310)
DEF_CALL6(EgoStdMat_init)
static __inline__ void call_func_01B12760_a(void *a, void *b, void *c, void *d, void *e, void *f, float *pf)
{
    void *m[6];
    m[0] = a;
    *pf = 1.0f;
    m[1] = b;
    m[2] = c;
    m[3] = d;
    m[4] = e;
    m[5] = f;
    EgoStdMat_init(m);
}

static __inline__ void call_EgoChr_init(void *a, void *b, s32 c, u8 d)
{
    MsgBB48_09086_01b07e68 m;
    m.c = c;
    m.a = a;
    m.b = b;
    m.d = d;
    EgoChr_init(&m);
}

s32 anima_summon_event_init(void)
{
    ego_targets_init_simple();
    g_packet_buf_start = g_packet_buf;
    op_oef2_set2(g_effect_oef2);
    op_oef2_set2(g_model_se_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 0xB, 2);
    op_oef2_sound_cue_multi(g_model_se_oef2, 0, 0x3E8, 2);

    {
        void *v1 = D_01B00B00;
        call_EgoTaskTag_init(v1);
    }

    call_EgoCtrl_init(&D_01B00B20, 0);
    D_01B00B20.b1B = 1;
    call_EgoCtrl_init(D_01B00B40, 0);

    call_EgoChr_init(&g_ego_chrs, &D_01B00B20, 0x14, 1);
    call_EgoChr_get_pos_thunk(&g_ego_chrs, &g_anima_start_pos);
    g_anima_start_pos.f[3] = 1.0f;

    call_func_01B0F5A0(&g_above_anima_pos, &D_01B00B20);
    sceVu0CopyVector(g_above_anima_pos.v20_09086_01b07e68.f, &g_anima_start_pos);
    g_above_anima_pos.v20_09086_01b07e68.f[1] -= 600.0f;

    call_func_01B0F5A0(&g_scene_origin_pos, &D_01B00B20);
    call_EgoChr_get_pos_thunk(&g_ego_chrs, g_scene_origin_pos.v20_09086_01b07e68.f);
    call_func_01B12760_a(D_01B00DE0, &D_01B00B20, D_01B008F0, &g_scene_origin_pos, g_root_rot, D_01B00890, &g_scene_origin_pos.v20_09086_01b07e68.f[3]);

    call_EgoChr_set_clip_thunk(&g_ego_chrs, 0);

    call_func_01B0F5A0(&g_anima_pos, &D_01B00B20);
    g_anima_pos.v20_09086_01b07e68.q = g_anima_start_pos.q;

    call_func_01B0F5A0(&g_anima_scale, &D_01B00B20);
    call_EgoChr_get_scale_thunk(&g_ego_chrs, g_anima_scale.v20_09086_01b07e68.f);

    call_func_01B11310(&g_anima_rot, &D_01B00B20);
    call_EgoChr_get_yaw16_thunk(&g_ego_chrs, g_anima_rot.v20_09086_01b07e68.f);

    call_EgoStdMat_init(&g_anima_mat, &D_01B00B20, D_01B008F0, &g_anima_pos, &g_anima_rot, &g_anima_scale);
    g_anima_mat.b14C = 1;

    call_EgoBonePos_init(D_01B022F0, &D_01B00B20, g_ego_chrs.p58, (void *)0x6B);

    call_func_01B11310(&g_scene_origin_rot, &D_01B00B20);
    g_scene_origin_rot.v20_09086_01b07e68.w[0] = g_anima_rot.v20_09086_01b07e68.w[0];
    g_scene_origin_rot.v20_09086_01b07e68.w[1] = g_anima_rot.v20_09086_01b07e68.w[1];
    g_scene_origin_rot.v20_09086_01b07e68.w[2] = g_anima_rot.v20_09086_01b07e68.w[2];

    call_EgoStdMat_init(g_scene_origin_mat, &D_01B00B20, D_01B008F0, &g_scene_origin_pos, &g_scene_origin_rot, D_01B00890);

    call_func_01B11310(&g_prop_rot, &D_01B00B20);
    g_prop_rot.v20_09086_01b07e68.w[0] = 0;
    g_prop_rot.v20_09086_01b07e68.w[1] = 0;
    g_prop_rot.v20_09086_01b07e68.w[2] = 0;

    call_func_01B0F5A0(&g_prop_scale, &D_01B00B20);
    sceVu0CopyVector(g_prop_scale.v20_09086_01b07e68.f, g_anima_scale.v20_09086_01b07e68.f);

    call_func_01B0F5A0(&g_prop_pos_offset, &D_01B00B20);
    g_prop_pos_offset.v20_09086_01b07e68.w[0] = 0;
    g_prop_pos_offset.v20_09086_01b07e68.w[2] = 0;
    g_prop_pos_offset.v20_09086_01b07e68.f[1] = g_anima_scale.v20_09086_01b07e68.f[1] * -350.0f;
    g_prop_pos_offset.v20_09086_01b07e68.w[3] = 0;

    call_EgoSumVec_init(g_prop_pos, &D_01B00B20, &g_prop_pos_offset, &g_above_anima_pos);

    call_EgoStdMat_init(&D_01B01FC0, &D_01B00B20, D_01B008F0, g_prop_pos, &g_prop_rot, &g_prop_scale);
    D_01B01FC0.b14C = 1;

    anima_summon_event_camera_start(g_camera_task);
    anima_summon_event_scene_start(g_scene_work);
    return 0;
}
