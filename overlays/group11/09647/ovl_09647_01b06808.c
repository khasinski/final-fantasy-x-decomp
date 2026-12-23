/* 9647 copy of the 9194 06F20 effect setup; the character handle is fetched after the
 * centre is computed. Overlay-local data keeps the 9194 names (D_01B00xxx at their 9194
 * addresses); units.json maps them to the 9647 layout. */
#include "common.h"
#include "vector_ops.h"

#include "ovl_resident.h"
typedef struct VecObj_09647_01b06808 {
    u8 pad00[0x20];
    float v20[4];
} VecObj_09647_01b06808;

typedef struct FlagObj_09647_01b06808 {
    u8 pad00[0x1B];
    u8 b1B;
} FlagObj_09647_01b06808;

typedef struct NodeObj_09647_01b06808 {
    u8 pad00[0x14C];
    u8 b14C;
} NodeObj_09647_01b06808;

typedef struct LinkObj_09647_01b06808 {
    u8 pad00[0x150];
    void *handle;
    s32 kind;
} LinkObj_09647_01b06808;

typedef struct OffsetObj_09647_01b06808 {
    u8 pad00[0x30];
    float v30[3];
} OffsetObj_09647_01b06808;

typedef struct CenterFrame_09647_01b06808 {
    float pos[4];
    float sum[4];
    float origin[4];
} CenterFrame_09647_01b06808;

typedef struct NodeFlagMsg_09647_01b06808 {
    void *node;
    u8 b4;
    u8 b5;
} NodeFlagMsg_09647_01b06808;

struct Chr;
struct Oef2Hdr;
extern void *g_packet_buf_start;
extern u8 g_particle_prop_ops[];
extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_id;
extern s32 g_target_count;
extern float g_caster_ground_y;
extern u8 g_target_ids[];
extern u8 g_root_pos[];
extern u8 g_ego_unit_scale[];
extern u8 g_root_rot[];
extern u8 g_root_mat[];
extern void *g_target_mdc;
extern u8 g_precam_task_tag[];
extern u8 g_task_tag[];
extern u8 g_ego_visit_mark;
extern FlagObj_09647_01b06808 g_scene_root;
extern FlagObj_09647_01b06808 g_precam_scene_root;
extern u8 g_effect_root[];
extern u8 g_precam_effect_root[];
extern VecObj_09647_01b06808 g_caster_pos;
extern VecObj_09647_01b06808 g_caster_rot;
extern NodeObj_09647_01b06808 g_caster_mat;
extern VecObj_09647_01b06808 g_target_center;
extern VecObj_09647_01b06808 g_caster_ground_pos;
extern float g_caster_start_pos[4];
extern float g_caster_to_target[4];
extern float g_beam_sweep_start[4];
extern float g_beam_sweep_vec[4];
extern struct Chr *g_caster_chr;
extern OffsetObj_09647_01b06808 g_beam_origin;
extern LinkObj_09647_01b06808 g_caster_bone_mat;
extern VecObj_09647_01b06808 g_beam_aim_pos;
extern s32 g_target_model_kind;
extern s32 g_target_model_id;
extern VecObj_09647_01b06808 g_caster_scale;
extern u8 g_scene_work_data[];
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;
extern u8 g_work_mem[];
extern u8 g_mdc_and_packet_buf[];

void Ch_GetPos(struct Chr *, float *, float *, float *);
float Ch_GetScaleX(struct Chr *);
float Ch_GetScaleY(struct Chr *);
float Ch_GetScaleZ(struct Chr *);
float Ch_GetDataScale(struct Chr *chr);
int MsGetChrModelID(s32);
int MsGetChrDir(s32, float *);
int MsGetChrMotionLevel(int);
void _pppInitData(void *, void *);
void pppInitEnv(void *, void *, void *, s32);

void ego_targets_init_battle(void);
void energy_ray_short_camera_start(void);
void energy_ray_short_scene_start(void *);
void EgoCtrl_init(void *);
void EgoVec_init(void *);
void EgoRtPos2_init(void *);
void EgoIVec_init(void *);
void EgoChrMat_init(void *);
void EgoChrMat_visit_thunk(void *);
void EgoBoneMat_init(void *);
void EgoTaskTag_init(void *);

typedef struct { void *obj; } PtrMsg_09647_01b06808;
typedef struct { void *obj; s32 arg; } InitMsg_09647_01b06808;
typedef struct { void *obj; FlagObj_09647_01b06808 *grp; } AttachMsg_09647_01b06808;
typedef struct { OffsetObj_09647_01b06808 *obj; FlagObj_09647_01b06808 *grp; LinkObj_09647_01b06808 *link; } OffsetMsg_09647_01b06808;
typedef struct { LinkObj_09647_01b06808 *obj; FlagObj_09647_01b06808 *grp; void *a; void *b; void *c; } LinkMsg_09647_01b06808;
typedef struct { NodeObj_09647_01b06808 *obj; FlagObj_09647_01b06808 *grp; void *res; VecObj_09647_01b06808 *pos; VecObj_09647_01b06808 *rot; VecObj_09647_01b06808 *scale; } NodeMsg_09647_01b06808;

static __inline__ void call_func_01B16308(void *a) { PtrMsg_09647_01b06808 m; m.obj = a; EgoTaskTag_init(&m); }
static __inline__ void call_func_01B0B3B0(void *a, s32 b) { InitMsg_09647_01b06808 m; m.obj = a; m.arg = b; EgoCtrl_init(&m); }
static __inline__ void call_func_01B0FC38(void *a, FlagObj_09647_01b06808 *b) { AttachMsg_09647_01b06808 m; m.obj = a; m.grp = b; EgoVec_init(&m); }
static __inline__ void call_func_01B107A0(void *a, FlagObj_09647_01b06808 *b) { AttachMsg_09647_01b06808 m; m.obj = a; m.grp = b; EgoIVec_init(&m); }
static __inline__ void call_func_01B10108(OffsetObj_09647_01b06808 *a, FlagObj_09647_01b06808 *b, LinkObj_09647_01b06808 *c) { OffsetMsg_09647_01b06808 m; m.obj = a; m.grp = b; m.link = c; EgoRtPos2_init(&m); }
static __inline__ void call_func_01B138E8(LinkObj_09647_01b06808 *a, FlagObj_09647_01b06808 *b, void *c, void *d, void *e) { LinkMsg_09647_01b06808 m; m.obj = a; m.grp = b; m.a = c; m.b = d; m.c = e; EgoBoneMat_init(&m); }
static __inline__ void call_func_01B11318(NodeObj_09647_01b06808 *a, FlagObj_09647_01b06808 *b, void *c, VecObj_09647_01b06808 *d, VecObj_09647_01b06808 *e, VecObj_09647_01b06808 *f) { NodeMsg_09647_01b06808 m; m.obj = a; m.grp = b; m.res = c; m.pos = d; m.rot = e; m.scale = f; EgoChrMat_init(&m); }

static __inline__ void call_func_01B113A0(void *node, u8 b)
{
    NodeFlagMsg_09647_01b06808 m;
    m.node = node;
    m.b5 = b;
    EgoChrMat_visit_thunk(&m);
}

#define SHARED_FN calc_center
#include "shared/calc_center_09194.inc.c"
#undef SHARED_FN

s32 energy_ray_short_init(void)
{
    float dir[4];
    float ofs[4];
    float angle;

    /* DEBT(FAKE): an empty asm that claims to write dir[0]. It emits nothing, but the call
       below must wait for it, which delays that call one issue slot in the first scheduling
       pass and gives retail's order for the setup that follows it. */
    __asm__("" : "=m"(dir[0]));
    ego_targets_init_battle();
    {
        u8 *base = g_mdc_and_packet_buf;
        g_target_mdc = base;
        g_packet_buf_start = base + 0x48000;
    }

    call_func_01B16308(g_task_tag);

    call_func_01B16308(g_precam_task_tag);

    call_func_01B0B3B0(&g_scene_root, 0);
    g_scene_root.b1B = 1;

    call_func_01B0B3B0(&g_precam_scene_root, 0);
    g_precam_scene_root.b1B = 1;

    call_func_01B0B3B0(g_effect_root, 0);

    call_func_01B0B3B0(g_precam_effect_root, 0);

    MsGetChrPos(g_caster_id, g_caster_start_pos);
    g_caster_start_pos[3] = 1.0f;

    call_func_01B0FC38(&g_caster_ground_pos, &g_scene_root);

    sceVu0CopyVector(g_caster_ground_pos.v20, g_caster_start_pos);
    g_caster_ground_pos.v20[1] = g_caster_ground_y;

    call_func_01B0FC38(&g_target_center, &g_scene_root);

    calc_center(g_target_center.v20);

    g_caster_chr = MsGetChrHandle(g_caster_id);

    call_func_01B107A0(&g_caster_rot, &g_scene_root);
    *(s32 *)&g_caster_rot.v20[0] = 0;

    MsGetChrDir(g_caster_id, &angle);
    *(s32 *)&g_caster_rot.v20[2] = 0;
    *(s32 *)&g_caster_rot.v20[1] = (s32)((4.712389f - angle) * 32768.0f / 3.1415927f);

    call_func_01B0FC38(&g_caster_pos, &g_scene_root);

    Ch_GetPos(g_caster_chr, &g_caster_pos.v20[0], &g_caster_pos.v20[1], &g_caster_pos.v20[2]);
    g_caster_pos.v20[3] = 1.0f;

    call_func_01B0FC38(&g_caster_scale, &g_scene_root);
    g_caster_scale.v20[0] = Ch_GetScaleX(g_caster_chr);
    g_caster_scale.v20[1] = Ch_GetScaleY(g_caster_chr);
    g_caster_scale.v20[2] = Ch_GetScaleZ(g_caster_chr);
    g_caster_scale.v20[3] = Ch_GetDataScale(g_caster_chr);

    call_func_01B11318(&g_caster_mat, &g_scene_root, g_root_mat, &g_caster_pos, &g_caster_rot, &g_caster_scale);
    g_caster_mat.b14C = 1;

    call_func_01B113A0(&g_caster_mat, g_ego_visit_mark);

    call_func_01B138E8(&g_caster_bone_mat, &g_scene_root, g_root_pos, g_root_rot, g_ego_unit_scale);
    g_caster_bone_mat.kind = 0x10;
    g_caster_bone_mat.handle = g_caster_chr;

    call_func_01B10108(&g_beam_origin, &g_scene_root, &g_caster_bone_mat);
    g_beam_origin.v30[0] = -0.3f;
    g_beam_origin.v30[1] = -0.2f;
    g_beam_origin.v30[2] = 0.0f;

    sceVu0SubVector(g_caster_to_target, g_target_center.v20, g_caster_start_pos);

    call_func_01B0FC38(&g_beam_aim_pos, &g_scene_root);

    sceVu0Normalize(dir, g_caster_to_target);
    dir[3] = dir[0];
    dir[0] = dir[2];
    dir[2] = -dir[3];
    ofs[1] = g_caster_ground_y;
    ofs[3] = 0.0f;

    switch (g_target_model_id = MsGetChrModelID(g_target_ids[0])) {
    case 0x1088:
        g_target_model_kind = 1;
        ofs[0] = dir[0] * 300.0f;
        ofs[2] = dir[2] * 300.0f;
        sceVu0AddVector(g_beam_sweep_start, g_target_center.v20, ofs);
        ofs[0] = dir[0] * 200.0f;
        ofs[2] = dir[2] * 200.0f;
        sceVu0SubVector(ofs, g_target_center.v20, ofs);
        break;
    case 0x1089:
        g_target_model_kind = 1;
        ofs[0] = dir[0] * -200.0f;
        ofs[2] = dir[2] * -200.0f;
        sceVu0AddVector(g_beam_sweep_start, g_target_center.v20, ofs);
        ofs[0] = dir[0] * -300.0f;
        ofs[2] = dir[2] * -300.0f;
        sceVu0SubVector(ofs, g_target_center.v20, ofs);
        break;
    case 0x108C:
        g_target_model_kind = 1;
        goto common; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x1071:
        g_target_model_kind = 1;
        switch (MsGetChrMotionLevel(g_target_ids[0])) {
        case 0:
            ofs[0] = dir[0] * 220.0f;
            ofs[2] = dir[2] * 220.0f;
            g_target_center.v20[1] -= 160.0f;
            sceVu0AddVector(g_beam_sweep_start, g_target_center.v20, ofs);
            ofs[0] = dir[0] * 10.0f;
            ofs[2] = dir[2] * 10.0f;
            sceVu0SubVector(ofs, g_target_center.v20, ofs);
            break;
        case 2:
            ofs[0] = dir[0] * 220.0f;
            ofs[2] = dir[2] * 220.0f;
            g_target_center.v20[1] -= 120.0f;
            sceVu0AddVector(g_beam_sweep_start, g_target_center.v20, ofs);
            ofs[0] = dir[0] * 10.0f;
            ofs[2] = dir[2] * 10.0f;
            sceVu0SubVector(ofs, g_target_center.v20, ofs);
            break;
        default:
            goto common; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x106B:
        g_target_model_kind = 2;
        goto common; /* DEBT(GOTO): preserve ee-gcc CFG */
    default:
        g_target_model_kind = 0;
    common:
        ofs[0] = dir[0] * 90.0f;
        ofs[2] = dir[2] * 90.0f;
        sceVu0AddVector(g_beam_sweep_start, g_target_center.v20, ofs);
        ofs[0] = dir[0] * 120.0f;
        ofs[2] = dir[2] * 120.0f;
        sceVu0SubVector(ofs, g_target_center.v20, ofs);
        break;
    }

    sceVu0SubVector(g_beam_sweep_vec, ofs, g_beam_sweep_start);
    g_beam_sweep_vec[1] = 0.0f;

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, 8, 0);

    _pppInitData(g_particle_cfg, g_particle_prop_ops);

    pppInitEnv(g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x80000);

    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);

    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);

    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, 6, 4), 0, 2);

    energy_ray_short_scene_start(g_scene_work_data);

    energy_ray_short_camera_start();

    Ch_EnClip(g_caster_chr, 0);
    return 0;
}
