#include "energy_ray.h"
#include "ego_init.h"
#include "scene_translation.h"
#include "vector_ops.h"

typedef struct RayVisit {
    void *node;
    u8 b4;
    u8 b5;
} RayVisit;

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
extern EgoTaskTag g_precam_task_tag;
extern EgoTaskTag g_task_tag;
extern u8 g_ego_visit_mark;
extern EgoNode g_scene_root;
extern EgoNode g_precam_scene_root;
extern u8 g_effect_root[];
extern u8 g_precam_effect_root[];
extern VecNode5008 g_caster_pos;
extern VecNode5008 g_caster_rot;
extern EgoStdMat g_caster_mat;
extern VecNode5008 g_target_center;
extern VecNode5008 g_caster_ground_pos;
extern float g_caster_start_pos[4];
extern float g_caster_to_target[4];
extern float g_beam_sweep_start[4];
extern float g_beam_sweep_vec[4];
extern struct Chr *g_caster_chr;
extern SceneTranslation g_beam_origin;
extern EgoBoneMat g_caster_bone_mat;
extern VecNode5008 g_beam_aim_pos;
extern s32 g_target_model_kind;
extern s32 g_target_model_id;
extern VecNode5008 g_caster_scale;
extern EnergyRayScene g_scene_work_data;
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;
extern u8 g_work_mem[];
extern u8 g_mdc_and_packet_buf[];

void Ch_GetPos(struct Chr *, float *, float *, float *);
int Ch_EnClip(struct Chr *, s32);
float Ch_GetScaleX(struct Chr *);
float Ch_GetScaleY(struct Chr *);
float Ch_GetScaleZ(struct Chr *);
float Ch_GetDataScale(struct Chr *chr);
struct Chr *MsGetChrHandle(s32);
int MsGetChrPos(s32, float *);
int MsGetChrDir(s32, float *);
int MsGetChrMotionLevel(int);
s8 MsEffectGetTargetFlag(u8);
void _pppInitData(void *, void *);
void pppInitEnv(void *, void *, void *, s32);
int op_oef2_stream_cue(void *, s32, s32);
extern int op_oef2_sound_cue_multi(struct Oef2Hdr *, u16, u16, int);
void op_oef2_set2(struct Oef2Hdr *);
void *op_oef2_a_get(struct Oef2Hdr *, int, int);
int op_oef2_tex_clut_cue_multi(struct Oef2Hdr *p, u16 start, u16 end, int mask);
void sceVu0Normalize(float *, float *);
void sceVu0AddVector(float *, float *, float *);
void sceVu0SubVector(float *, float *, float *);

void ego_targets_init_battle(void);
void energy_ray_camera_start(void);
void func_01B0BAC0(void *);
void func_01B10348(void *);
void EgoRtPos2_init(void *);
void func_01B10EB0(void *);
void EgoChrMat_init(void *);
void EgoChrMat_visit_thunk(void *);
void func_01B13FF8(void *);

typedef struct { void *obj; s32 arg; } RayNodeInit;
typedef struct { void *obj; EgoNode *grp; } RayAttach;
typedef struct { SceneTranslation *obj; EgoNode *grp; EgoBoneMat *link; } RayTranslationInit;
typedef struct { EgoBoneMat *obj; EgoNode *grp; void *a; void *b; void *c; } RayBoneInit;
typedef struct { EgoStdMat *obj; EgoNode *grp; void *res; VecNode5008 *pos; VecNode5008 *rot; VecNode5008 *scale; } RayMatrixInit;

static __inline__ void call_func_01B0BAC0(void *a, s32 b) { RayNodeInit m; m.obj = a; m.arg = b; func_01B0BAC0(&m); }
static __inline__ void call_func_01B10348(void *a, EgoNode *b) { RayAttach m; m.obj = a; m.grp = b; func_01B10348(&m); }
static __inline__ void call_func_01B10EB0(void *a, EgoNode *b) { RayAttach m; m.obj = a; m.grp = b; func_01B10EB0(&m); }
static __inline__ void call_func_01B10818(SceneTranslation *a, EgoNode *b, EgoBoneMat *c) { RayTranslationInit m; m.obj = a; m.grp = b; m.link = c; EgoRtPos2_init(&m); }
static __inline__ void call_func_01B13FF8(EgoBoneMat *a, EgoNode *b, void *c, void *d, void *e) { RayBoneInit m; m.obj = a; m.grp = b; m.a = c; m.b = d; m.c = e; func_01B13FF8(&m); }
static __inline__ void call_func_01B11A28(EgoStdMat *a, EgoNode *b, void *c, VecNode5008 *d, VecNode5008 *e, VecNode5008 *f) { RayMatrixInit m; m.obj = a; m.grp = b; m.res = c; m.pos = d; m.rot = e; m.scale = f; EgoChrMat_init(&m); }

static __inline__ void call_func_01B11AB0(void *node, u8 b)
{
    RayVisit m;
    m.node = node;
    m.b5 = b;
    EgoChrMat_visit_thunk(&m);
}

#define SHARED_FN calc_center
#include "shared/calc_center_09194.inc.c"
#undef SHARED_FN

s32 energy_ray_init(void)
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

    ego_task_tag_init(&g_task_tag);

    ego_task_tag_init(&g_precam_task_tag);

    call_func_01B0BAC0(&g_scene_root, 0);
    g_scene_root.b1B = 1;

    call_func_01B0BAC0(&g_precam_scene_root, 0);
    g_precam_scene_root.b1B = 1;

    call_func_01B0BAC0(g_effect_root, 0);

    call_func_01B0BAC0(g_precam_effect_root, 0);

    MsGetChrPos(g_caster_id, g_caster_start_pos);
    g_caster_start_pos[3] = 1.0f;

    call_func_01B10348(&g_caster_ground_pos, &g_scene_root);

    sceVu0CopyVector(g_caster_ground_pos.vec20, g_caster_start_pos);
    g_caster_ground_pos.vec20[1] = g_caster_ground_y;

    g_caster_chr = MsGetChrHandle(g_caster_id);

    call_func_01B10348(&g_target_center, &g_scene_root);

    calc_center(g_target_center.vec20);

    call_func_01B10EB0(&g_caster_rot, &g_scene_root);
    *(s32 *)&g_caster_rot.vec20[0] = 0;

    MsGetChrDir(g_caster_id, &angle);
    *(s32 *)&g_caster_rot.vec20[2] = 0;
    *(s32 *)&g_caster_rot.vec20[1] = (s32)((4.712389f - angle) * 32768.0f / 3.1415927f);

    call_func_01B10348(&g_caster_pos, &g_scene_root);

    Ch_GetPos(g_caster_chr, &g_caster_pos.vec20[0], &g_caster_pos.vec20[1], &g_caster_pos.vec20[2]);
    g_caster_pos.vec20[3] = 1.0f;

    call_func_01B10348(&g_caster_scale, &g_scene_root);
    g_caster_scale.vec20[0] = Ch_GetScaleX(g_caster_chr);
    g_caster_scale.vec20[1] = Ch_GetScaleY(g_caster_chr);
    g_caster_scale.vec20[2] = Ch_GetScaleZ(g_caster_chr);
    g_caster_scale.vec20[3] = Ch_GetDataScale(g_caster_chr);

    call_func_01B11A28(&g_caster_mat, &g_scene_root, g_root_mat, &g_caster_pos, &g_caster_rot, &g_caster_scale);
    g_caster_mat.order = 1;

    call_func_01B11AB0(&g_caster_mat, g_ego_visit_mark);

    call_func_01B13FF8(&g_caster_bone_mat, &g_scene_root, g_root_pos, g_root_rot, g_ego_unit_scale);
    g_caster_bone_mat.bone = 0x10;
    g_caster_bone_mat.chr = g_caster_chr;

    call_func_01B10818(&g_beam_origin, &g_scene_root, &g_caster_bone_mat);
    g_beam_origin.translation[0] = -0.3f;
    g_beam_origin.translation[1] = -0.2f;
    g_beam_origin.translation[2] = 0.0f;

    sceVu0SubVector(g_caster_to_target, g_target_center.vec20, g_caster_start_pos);

    call_func_01B10348(&g_beam_aim_pos, &g_scene_root);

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
        sceVu0AddVector(g_beam_sweep_start, g_target_center.vec20, ofs);
        ofs[0] = dir[0] * 200.0f;
        ofs[2] = dir[2] * 200.0f;
        sceVu0SubVector(ofs, g_target_center.vec20, ofs);
        break;
    case 0x1089:
        g_target_model_kind = 1;
        ofs[0] = dir[0] * -200.0f;
        ofs[2] = dir[2] * -200.0f;
        sceVu0AddVector(g_beam_sweep_start, g_target_center.vec20, ofs);
        ofs[0] = dir[0] * -300.0f;
        ofs[2] = dir[2] * -300.0f;
        sceVu0SubVector(ofs, g_target_center.vec20, ofs);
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
            g_target_center.vec20[1] -= 160.0f;
            sceVu0AddVector(g_beam_sweep_start, g_target_center.vec20, ofs);
            ofs[0] = dir[0] * 10.0f;
            ofs[2] = dir[2] * 10.0f;
            sceVu0SubVector(ofs, g_target_center.vec20, ofs);
            break;
        case 2:
            ofs[0] = dir[0] * 220.0f;
            ofs[2] = dir[2] * 220.0f;
            g_target_center.vec20[1] -= 120.0f;
            sceVu0AddVector(g_beam_sweep_start, g_target_center.vec20, ofs);
            ofs[0] = dir[0] * 10.0f;
            ofs[2] = dir[2] * 10.0f;
            sceVu0SubVector(ofs, g_target_center.vec20, ofs);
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
        sceVu0AddVector(g_beam_sweep_start, g_target_center.vec20, ofs);
        ofs[0] = dir[0] * 120.0f;
        ofs[2] = dir[2] * 120.0f;
        sceVu0SubVector(ofs, g_target_center.vec20, ofs);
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

    energy_ray_scene_start(&g_scene_work_data);

    energy_ray_camera_start();

    Ch_EnClip(g_caster_chr, 0);
    return 0;
}
