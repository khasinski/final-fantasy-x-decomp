#include "ego_init.h"

struct TrailModel;
struct ShapeAnimation;

/* One beam of the energy ray: a laser along the points that its emitter leaves on the ground. */
typedef struct EnergyRayBeam {
    EgoFloat4 points[64];
    EgoTask damageTask;         /* 0x400 */
    EgoTask motionTask;         /* 0x418 */
    u8 emitter[0x110];          /* 0x430 EgoLzrMv */
    u8 laser[0x2440];           /* 0x540 EgoLzr, then the hits of the damage task */
    EgoVec scale;               /* 0x2980 */
    EgoIVec rotation;           /* 0x29B0 */
    EgoStdMat transform[SCENE_54A0_SUB29E0_SIZE / sizeof(EgoStdMat)]; /* 0x29E0 */
    int spin[3];                /* 0x2B30 for one matrix */
    int damageState;            /* 0x2B3C */
    int motionState;            /* 0x2B40 */
    int hitCount;               /* 0x2B44 */
    float hitTime;              /* 0x2B48 */
    float nextHit;              /* 0x2B4C */
    float motionTime;           /* 0x2B50 */
} EnergyRayBeam;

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
static __inline__ void ego_lzr_mv_init_with_mdc(void *emitter, EgoNode *parent, EgoFloat4 *points, u16 capacity,
                                                u16 stride, EgoStdMat *source, EgoStdMat *target, EgoChr *chr,
                                                void *mdc)
{
    struct {
        void *emitter;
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

static __inline__ void ego_lzr_init(void *laser, EgoNode *parent, EgoStdMat *root, void *emitter, EgoStdMat *tip,
                                    struct ShapeAnimation *sprite, struct TrailModel *model, int projected)
{
    struct {
        void *laser;
        EgoNode *parent;
        EgoStdMat *root;
        void *emitter;
        EgoStdMat *tip;
        struct ShapeAnimation *sprite;
        struct TrailModel *model;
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

void SCENE_54A0_FUNC(EnergyRayBeam *beam, EgoStdMat *target)
{
    EgoFloat4 unused[2]; /* DEBT(PADDING): 32 bytes of the stack, nothing uses them */
    int projected;

    ego_task_init(&beam->damageTask, energy_ray_beam_damage_task, beam);
    ego_task_push_back(&g_task_tag, &beam->damageTask);
    beam->damageState = 1;
    ego_task_init(&beam->motionTask, energy_ray_beam_motion_task, beam);
    ego_task_push_back(&g_task_tag, &beam->motionTask);
    beam->motionState = 0;

    ego_vec_init(&beam->scale, &g_scene_root);
    beam->scale.v.x = 1.0f;
    beam->scale.v.y = 1.0f;
    beam->scale.v.z = 1.0f;
    beam->scale.v.w = 1.0f;
    ego_ivec_init(&beam->rotation, &g_scene_root);
    ego_std_mat_init(&beam->transform[0], &g_scene_root, &g_root_mat, &g_beam_aim_pos, &beam->rotation, &beam->scale);
    ego_lzr_mv_init_with_mdc(beam->emitter, &g_scene_root, beam->points, 64, sizeof(EgoFloat4), &beam->transform[0],
                             target, &g_target_ego_chr, g_target_mdc);
    sceVu0CopyVector(&g_beam_aim_pos.v, &g_beam_sweep_start);
    if (g_target_model_kind == 1) {
        projected = 1;
    } else {
        projected = 0;
    }
    ego_lzr_init(beam->laser, &g_effect_root, &g_root_mat, beam->emitter, target, op_oef2_a_get(g_effect_oef2, 9, 0),
                 op_oef2_a_get(g_effect_oef2, 4, 0), projected);

    beam->spin[0] = ((MsRnd() % 20) << 14) / 90;
    beam->spin[1] = ((MsRnd() % 20) << 14) / 90;
    beam->spin[2] = ((MsRnd() % 20) << 14) / 90;
    beam->hitTime = 0.0f;
    beam->nextHit = 1.6f;
    beam->motionTime = 0.0f;
}
