/* 9647 copy of the 9194 06F20 effect setup; the character handle is fetched after the
 * centre is computed. Overlay-local data keeps the 9194 names (D_01B00xxx at their 9194
 * addresses); units.json maps them to the 9647 layout. */
#include "ego_objects.h"
#include "vector_ops.h"
#include "ffx/oef2.h"
#include "ovl_resident.h"

/* Transform like EgoStdMat, of another class. */
typedef struct TurnMat {
    EgoStdMat base;
} TurnMat;

struct HeapMgr;
extern void *g_packet_buf_start;
extern u8 g_particle_prop_ops[];
extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_id;
extern s32 g_target_count;
extern float g_caster_ground_y;
extern u8 g_target_ids[];
extern EgoVec g_root_pos;               /* origin */
extern EgoVec g_ego_unit_scale;
extern EgoIVec g_root_rot;              /* no rotation */
extern EgoStdMat g_root_mat;            /* world */
extern void *g_target_mdc;
extern EgoTaskTag g_precam_task_tag;
extern EgoTaskTag g_task_tag;
extern u8 g_ego_visit_mark;
extern EgoNode g_scene_root;
extern EgoNode g_precam_scene_root;
extern EgoNode g_effect_root;
extern EgoNode g_precam_effect_root;
extern EgoVec g_caster_pos;               /* position of the caster */
extern EgoIVec g_caster_rot;              /* rotation of the caster */
extern TurnMat g_caster_mat;              /* transform of the caster */
extern EgoVec g_target_center;               /* center of the targets */
extern EgoVec g_caster_ground_pos;
extern float g_caster_start_pos[4];
extern float g_caster_to_target[4];
extern float g_beam_sweep_start[4];
extern float g_beam_sweep_vec[4];
extern Chr *g_caster_chr;
extern SceneTranslation g_beam_origin;     /* mouth of the caster */
extern EgoBoneMat g_caster_bone_mat;
extern EgoVec g_beam_aim_pos;
extern s32 g_target_model_kind;
extern s32 g_target_model_id;
extern EgoVec g_caster_scale;               /* scale of the caster */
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
void EgoChrMat_init(void *);
void EgoChrMat_visit_thunk(void *);

static __inline__ void turn_mat_init(TurnMat *mat, EgoNode *parent, EgoStdMat *parentMat, EgoVec *position,
                                     EgoIVec *rotation, EgoVec *scale)
{
    struct { TurnMat *mat; EgoNode *parent; EgoStdMat *parentMat; EgoVec *position; EgoIVec *rotation; EgoVec *scale; } m;
    m.mat = mat;
    m.parent = parent;
    m.parentMat = parentMat;
    m.position = position;
    m.rotation = rotation;
    m.scale = scale;
    EgoChrMat_init(&m);
}

static __inline__ void turn_mat_visit(TurnMat *mat, u8 mark)
{
    struct { TurnMat *mat; u8 done, mark; } m;
    m.mat = mat;
    m.mark = mark;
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
    ego_task_tag_init(&g_task_tag);
    ego_task_tag_init(&g_precam_task_tag);
    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.b1B = 1;
    ego_ctrl_init(&g_precam_scene_root, 0);
    g_precam_scene_root.b1B = 1;
    ego_ctrl_init(&g_effect_root, 0);
    ego_ctrl_init(&g_precam_effect_root, 0);
    MsGetChrPos(g_caster_id, g_caster_start_pos);
    g_caster_start_pos[3] = 1.0f;
    ego_vec_init(&g_caster_ground_pos, &g_scene_root);
    sceVu0CopyVector(&g_caster_ground_pos.v, g_caster_start_pos);
    g_caster_ground_pos.v.y = g_caster_ground_y;
    ego_vec_init(&g_target_center, &g_scene_root);

    calc_center(&g_target_center.v);
    g_caster_chr = MsGetChrHandle(g_caster_id);
    ego_ivec_init(&g_caster_rot, &g_scene_root);
    g_caster_rot.v.x = 0;
    MsGetChrDir(g_caster_id, &angle);
    g_caster_rot.v.z = 0;
    g_caster_rot.v.y = (s32)((4.712389f - angle) * 32768.0f / 3.1415927f);
    ego_vec_init(&g_caster_pos, &g_scene_root);
    Ch_GetPos(g_caster_chr, &g_caster_pos.v.x, &g_caster_pos.v.y, &g_caster_pos.v.z);
    g_caster_pos.v.w = 1.0f;
    ego_vec_init(&g_caster_scale, &g_scene_root);
    g_caster_scale.v.x = Ch_GetScaleX(g_caster_chr);
    g_caster_scale.v.y = Ch_GetScaleY(g_caster_chr);
    g_caster_scale.v.z = Ch_GetScaleZ(g_caster_chr);
    g_caster_scale.v.w = Ch_GetDataScale(g_caster_chr);
    turn_mat_init(&g_caster_mat, &g_scene_root, &g_root_mat, &g_caster_pos, &g_caster_rot, &g_caster_scale);
    g_caster_mat.base.order = 1;
    turn_mat_visit(&g_caster_mat, g_ego_visit_mark);
    ego_bone_mat_init(&g_caster_bone_mat, &g_scene_root, &g_root_pos, &g_root_rot, &g_ego_unit_scale);
    g_caster_bone_mat.bone = 0x10;
    g_caster_bone_mat.chr = g_caster_chr;
    ego_rt_pos2_init(&g_beam_origin, &g_scene_root, &g_caster_bone_mat.base);
    g_beam_origin.translation[0] = -0.3f;
    g_beam_origin.translation[1] = -0.2f;
    g_beam_origin.translation[2] = 0.0f;
    sceVu0SubVector(g_caster_to_target, &g_target_center.v, g_caster_start_pos);
    ego_vec_init(&g_beam_aim_pos, &g_scene_root);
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
        sceVu0AddVector(g_beam_sweep_start, &g_target_center.v, ofs);
        ofs[0] = dir[0] * 200.0f;
        ofs[2] = dir[2] * 200.0f;
        sceVu0SubVector(ofs, &g_target_center.v, ofs);
        break;
    case 0x1089:
        g_target_model_kind = 1;
        ofs[0] = dir[0] * -200.0f;
        ofs[2] = dir[2] * -200.0f;
        sceVu0AddVector(g_beam_sweep_start, &g_target_center.v, ofs);
        ofs[0] = dir[0] * -300.0f;
        ofs[2] = dir[2] * -300.0f;
        sceVu0SubVector(ofs, &g_target_center.v, ofs);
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
            g_target_center.v.y -= 160.0f;
            sceVu0AddVector(g_beam_sweep_start, &g_target_center.v, ofs);
            ofs[0] = dir[0] * 10.0f;
            ofs[2] = dir[2] * 10.0f;
            sceVu0SubVector(ofs, &g_target_center.v, ofs);
            break;
        case 2:
            ofs[0] = dir[0] * 220.0f;
            ofs[2] = dir[2] * 220.0f;
            g_target_center.v.y -= 120.0f;
            sceVu0AddVector(g_beam_sweep_start, &g_target_center.v, ofs);
            ofs[0] = dir[0] * 10.0f;
            ofs[2] = dir[2] * 10.0f;
            sceVu0SubVector(ofs, &g_target_center.v, ofs);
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
        sceVu0AddVector(g_beam_sweep_start, &g_target_center.v, ofs);
        ofs[0] = dir[0] * 120.0f;
        ofs[2] = dir[2] * 120.0f;
        sceVu0SubVector(ofs, &g_target_center.v, ofs);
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
