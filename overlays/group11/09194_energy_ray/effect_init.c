#include "shared/ego/character/targets_init.h"
#include "shared/particle/particle_resource_bindings.h"
#include "ffx/oef2_sound.h"
#include "shared/particle/beam/energy_ray_scene.h"
#include "shared/ego/objects.h"
#include "shared/math/vector_ops.h"
#include "ffx/oef2.h"

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_id;
extern s32 g_target_count;
extern float g_caster_ground_y;
extern u8 g_target_ids[];
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern void *g_target_mdc;
extern EgoTaskTag g_precam_task_tag;
extern EgoTaskTag g_task_tag;
extern u8 g_ego_visit_mark;
extern EgoNode g_scene_root;
extern EgoNode g_precam_scene_root;
extern EgoNode g_effect_root;
extern EgoNode g_precam_effect_root;
extern EgoVec g_caster_pos;
extern EgoIVec g_caster_rot;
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
extern EgoVec g_caster_scale;
extern EnergyRayScene g_scene_work_data;
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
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
extern int op_oef2_sound_cue_multi(struct Oef2Hdr *, u16, u16, int);
void op_oef2_set2(void *);
int op_oef2_tex_clut_cue_multi(struct Oef2Hdr *p, u16 start, u16 end, int mask);
void sceVu0Normalize(float *, float *);
void sceVu0AddVector(float *, float *, float *);
void sceVu0SubVector(float *, float *, float *);

void energy_ray_camera_start(void);
void EgoCtrl_init(void *);
void EgoVec_init(void *);
void EgoIVec_init(void *);
void EgoChrMat_init(void *);
void EgoChrMat_visit_thunk(void *);
void EgoBoneMat_init(void *);

static __inline__ void init_scene_root(EgoNode *node, EgoNode *parent)
{
    EgoAttachArg m;
    m.node = node;
    m.parent = parent;
    EgoCtrl_init(&m);
}

/* Both vector constructors take the address of the whole object. */
typedef struct {
    void *obj;
    EgoNode *parent;
} RayAttach;

static __inline__ void init_scene_vector(void *node, EgoNode *parent)
{
    RayAttach m;
    m.obj = node;
    m.parent = parent;
    EgoVec_init(&m);
}

static __inline__ void init_scene_rotation(EgoIVec *rotation, EgoNode *parent)
{
    RayAttach m;
    m.obj = rotation;
    m.parent = parent;
    EgoIVec_init(&m);
}

static __inline__ void init_bone_matrix(EgoBoneMat *mat, EgoNode *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scale)
{
    struct {
        EgoBoneMat *object;
        EgoNode *parent;
        void *position;
        void *rotation;
        void *scale;
    } m;
    m.object = mat;
    m.parent = parent;
    m.position = pos;
    m.rotation = rot;
    m.scale = scale;
    EgoBoneMat_init(&m);
}

static __inline__ void init_character_matrix(EgoStdMat *mat, EgoNode *parent, EgoStdMat *base,
                                         EgoVec *pos, EgoIVec *rot, EgoVec *scale)
{
    struct {
        EgoStdMat *obj;
        EgoNode *ringParent;
        void *parent;
        EgoVec *positionNode;
        EgoIVec *rotationNode;
        EgoVec *scaleNode;
    } m;
    m.obj = mat;
    m.ringParent = parent;
    m.parent = base;
    m.positionNode = pos;
    m.rotationNode = rot;
    m.scaleNode = scale;
    EgoChrMat_init(&m);
}

static __inline__ void visit_character_matrix(EgoStdMat *node, u8 mark)
{
    EgoChrMatVisit m;
    m.node = node;
    m.mark = mark;
    EgoChrMat_visit_thunk(&m);
}

#define SHARED_FN calc_center
#include "energy_ray_target_center.inc.c"
#undef SHARED_FN

s32 energy_ray_init(int id)
{
    float dir[4];
    float ofs[4];
    float angle;

    ego_targets_init_battle(id);
    {
        u8 *base = g_mdc_and_packet_buf;
        g_target_mdc = base;
        g_packet_buf_start = base + 0x48000;
    }

    ego_task_tag_init(&g_task_tag);

    ego_task_tag_init(&g_precam_task_tag);

    init_scene_root(&g_scene_root, 0);
    g_scene_root.b1B = 1;

    init_scene_root(&g_precam_scene_root, 0);
    g_precam_scene_root.b1B = 1;

    init_scene_root(&g_effect_root, 0);

    init_scene_root(&g_precam_effect_root, 0);

    MsGetChrPos(g_caster_id, g_caster_start_pos);
    g_caster_start_pos[3] = 1.0f;

    init_scene_vector(&g_caster_ground_pos, &g_scene_root);

    sceVu0CopyVector(g_caster_ground_pos.vec20, g_caster_start_pos);
    g_caster_ground_pos.vec20[1] = g_caster_ground_y;

    g_caster_chr = MsGetChrHandle(g_caster_id);

    init_scene_vector(&g_target_center, &g_scene_root);

    calc_center(g_target_center.vec20);

    init_scene_rotation(&g_caster_rot, &g_scene_root);
    g_caster_rot.v.x = 0;

    MsGetChrDir(g_caster_id, &angle);
    g_caster_rot.v.z = 0;
    g_caster_rot.v.y = (s32)((4.712389f - angle) * 32768.0f / 3.1415927f);

    init_scene_vector(&g_caster_pos, &g_scene_root);

    Ch_GetPos(g_caster_chr, &g_caster_pos.v.x, &g_caster_pos.v.y, &g_caster_pos.v.z);
    g_caster_pos.v.w = 1.0f;

    init_scene_vector(&g_caster_scale, &g_scene_root);
    g_caster_scale.v.x = Ch_GetScaleX(g_caster_chr);
    g_caster_scale.v.y = Ch_GetScaleY(g_caster_chr);
    g_caster_scale.v.z = Ch_GetScaleZ(g_caster_chr);
    g_caster_scale.v.w = Ch_GetDataScale(g_caster_chr);

    init_character_matrix(&g_caster_mat, &g_scene_root, &g_root_mat, &g_caster_pos, &g_caster_rot, &g_caster_scale);
    g_caster_mat.order = 1;

    visit_character_matrix(&g_caster_mat, g_ego_visit_mark);

    init_bone_matrix(&g_caster_bone_mat, &g_scene_root, &g_root_pos, &g_root_rot, &g_ego_unit_scale);
    g_caster_bone_mat.bone = 0x10;
    g_caster_bone_mat.chr = g_caster_chr;

    ego_rt_pos2_init(&g_beam_origin, &g_scene_root, &g_caster_bone_mat.base);
    g_beam_origin.translation[0] = -0.3f;
    g_beam_origin.translation[1] = -0.2f;
    g_beam_origin.translation[2] = 0.0f;

    sceVu0SubVector(g_caster_to_target, g_target_center.vec20, g_caster_start_pos);

    init_scene_vector(&g_beam_aim_pos, &g_scene_root);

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
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_PARTICLES, 0);

    _pppInitData(g_particle_cfg, &g_particle_prop_ops);

    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x80000);

    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);

    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);

    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, OEF2_TABLE_SOUNDS, 4), 0, 2);

    energy_ray_scene_start(&g_scene_work_data);

    energy_ray_camera_start();

    Ch_EnClip(g_caster_chr, 0);
    return 0;
}
