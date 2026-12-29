#include "shared/particle/beam/energy_ray_beam.h"
#include "ffx/oef2.h"

/* 0x29E0: one matrix in the short version, two in the long one */
#if SCENE_54A0_SUB29E0_SIZE == 0x150
typedef EnergyRayShortBeam SceneBeam;
#else
typedef EnergyRayLongBeam SceneBeam;
#endif

extern void energy_ray_beam_damage_task(EgoTaskCall *);
extern void energy_ray_beam_motion_task(EgoTaskCall *);
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoStdMat g_root_mat;
extern EgoVec g_beam_aim_pos;
extern EgoChr g_target_ego_chr;
extern EgoFloat4 g_beam_sweep_start;
extern void *g_target_mdc;
extern struct Oef2Hdr *g_effect_oef2;
extern int g_target_model_kind;

extern void EgoLzrMv_init_with_mdc(void *);
extern void EgoLzr_init(void *);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern int MsRnd(void);

/* Emitter that leaves its points in a ring buffer of `capacity` entries. */
static __inline__ void ego_lzr_mv_init_with_mdc(TrailAttachment *emitter, EgoNode *parent, EgoFloat4 *points, u16 capacity,
                                                u16 stride, EgoStdMat *source, EgoStdMat *target, EgoChr *chr,
                                                void *mdc)
{
    struct {
        TrailAttachment *emitter;
        EgoNode *parent;
        EgoFloat4 *points;
        u16 capacity, stride;
        EgoStdMat *source;
        EgoStdMat *target;
        EgoChr *chr;
        void *mdc;
    } m;
    m.emitter = emitter;
    m.parent = parent;
    m.points = points;
    m.capacity = capacity;
    m.stride = stride;
    m.source = source;
    m.target = target;
    m.chr = chr;
    m.mdc = mdc;
    EgoLzrMv_init_with_mdc(&m);
}

static __inline__ void ego_lzr_init(TrailEffect *laser, EgoNode *parent, EgoStdMat *root, TrailAttachment *emitter, EgoStdMat *tip,
                                    ShapeAnimation *sprite, TrailModel *model, int projected)
{
    struct {
        TrailEffect *laser;
        EgoNode *parent;
        EgoStdMat *root;
        TrailAttachment *emitter;
        EgoStdMat *tip;
        ShapeAnimation *sprite;
        TrailModel *model;
        int projected;
    } m;
    m.laser = laser;
    m.parent = parent;
    m.root = root;
    m.emitter = emitter;
    m.tip = tip;
    m.sprite = sprite;
    m.model = model;
    m.projected = projected;
    EgoLzr_init(&m);
}

void SCENE_54A0_FUNC(SceneBeam *beam, EgoStdMat *target)
{
    EgoFloat4 unused[2]; /* DEBT(PADDING): 32 bytes of the stack, nothing uses them */
    int projected;

    ego_task_init(&beam->damageTask, energy_ray_beam_damage_task, beam);
    ego_task_push_back(&g_task_tag, &beam->damageTask);
    beam->damageState = 1;
    ego_task_init(&beam->motionTask, energy_ray_beam_motion_task, beam);
    ego_task_push_back(&g_task_tag, &beam->motionTask);
    beam->state = 0;

    ego_vec_init(&beam->scale, &g_scene_root);
    beam->scale.v.x = 1.0f;
    beam->scale.v.y = 1.0f;
    beam->scale.v.z = 1.0f;
    beam->scale.v.w = 1.0f;
    ego_ivec_init(&beam->rotation, &g_scene_root);
    ego_std_mat_init(&beam->transform, &g_scene_root, &g_root_mat, &g_beam_aim_pos, &beam->rotation, &beam->scale);
    ego_lzr_mv_init_with_mdc(&beam->emitter, &g_scene_root, beam->points, 64, sizeof(EgoFloat4), &beam->transform,
                             target, &g_target_ego_chr, g_target_mdc);
    sceVu0CopyVector(&g_beam_aim_pos.v, &g_beam_sweep_start);
    if (g_target_model_kind == 1) {
        projected = 1;
    } else {
        projected = 0;
    }
    ego_lzr_init(&beam->laser, &g_effect_root, &g_root_mat, &beam->emitter, target, op_oef2_a_get(g_effect_oef2, 9, 0),
                 op_oef2_a_get(g_effect_oef2, OEF2_TABLE_MODELS, 0), projected);

    beam->spin[0] = ((MsRnd() % 20) << 14) / 90;
    beam->spin[1] = ((MsRnd() % 20) << 14) / 90;
    beam->spin[2] = ((MsRnd() % 20) << 14) / 90;
    beam->damageTime = 0.0f;
    beam->nextHitTime = 1.6f;
    beam->time = 0.0f;
}
