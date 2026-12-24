/* PAL 0x01B02188, container 09222 (1,016 B). */
#include "scene.h"
#include "ego_objects.h"
#include "ovl_resident.h"
#include "ffx/oef2.h"

typedef int int128 __attribute__((mode(TI)));

extern struct Oef2Hdr *g_effect_oef2;
extern u8 g_target_ids;
extern EgoVec g_root_pos;
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoIVec g_caster_ang;
extern float g_caster_world_mtx[4][4];
extern EgoFloat4 g_target_pos_vec;
extern EgoStdMat g_target_mat;
extern EgoSe g_shot_ses[2];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern float Ch_GetJimen(void *);
extern void seed_cannon_shot_task(EgoTaskCall *);
extern void EgoTrwGdHit_init(void *);
extern void func_01B0C360(void *);

static __inline__ void init_traj(
    EgoTrwGdHit *obj, EgoVec *pos, EgoFloat4 *dst, float ground, float gravity, int pickLater, float minTime, float *speed
)
{
    EgoTrwGdHitInit m;
    m.obj = obj;
    m.parent = pos;
    m.target = dst;
    m.ground = ground;
    m.gravity = gravity;
    m.pickLater = pickLater;
    m.minTime = minTime;
    m.speed = speed;
    EgoTrwGdHit_init(&m);
}

static __inline__ void init_mdl(EgoOmd *obj, EgoNode *parent, EgoStdMat *mat, void *res)
{
    struct { EgoOmd *obj; EgoNode *parent; EgoStdMat *mat; void *res; } m;
    m.obj = obj;
    m.parent = parent;
    m.mat = mat;
    m.res = res;
    func_01B0C360(&m);
}

void seed_cannon_shot_start(SeedCannonShot *s1)
{
    float v0[4];
    float fval;
    void *res;

    ego_vec_init(&s1->muzzlePos, &g_scene_root);
    v0[0] = 0.0f;
    v0[1] = -7.5f;
    v0[2] = -10.0f;
    v0[3] = 1.0f;
    sceVu0ApplyMatrix(&s1->muzzlePos.v, g_caster_world_mtx, v0);

    ego_vec_init(&s1->muzzleScale, &g_scene_root);
    s1->muzzleScale.v.x = 1.0f;
    s1->muzzleScale.v.y = 1.0f;
    s1->muzzleScale.v.z = 1.0f;
    s1->muzzleScale.v.w = 0.6f;

    ego_std_mat_init(&s1->muzzleMat, &g_scene_root, &g_root_mat, &s1->muzzlePos, &g_caster_ang, &s1->muzzleScale);
    ego_part_init(&s1->muzzlePart, &g_effect_root, &s1->muzzleMat, g_particle_cfg, &g_particle_heap_mgr, 1);

    ego_vec_init(&s1->seedPos, &g_scene_root);
    *(int128 *)&s1->seedPos.v = *(int128 *)&s1->muzzlePos.v;

    ego_vec_init(&s1->seedScale, &g_scene_root);
    s1->seedScale.v.x = 1.0f;
    s1->seedScale.v.y = 1.0f;
    s1->seedScale.v.z = 1.0f;
    s1->seedScale.v.w = 0.002f;

    ego_ivec_init(&s1->seedRot, &g_scene_root);
    *(unsigned long *)&s1->seedRot.v.x = 0;
    *(unsigned long *)&s1->seedRot.v.z = 0;

    ego_add_ivec_init(&s1->seedSpin, &s1->seedRot);
    s1->seedSpin.v.x = 0x2000;
    s1->seedSpin.v.y = 0x1000;
    *(unsigned long *)&s1->seedSpin.v.z = 0;

    ego_std_mat_init(&s1->seedMat, &g_scene_root, &g_root_mat, &s1->seedPos, &s1->seedRot, &s1->seedScale);

    sceVu0CopyVector(&s1->targetPos, &g_target_pos_vec);
    fval = Ch_GetJimen(MsGetChrHandle(g_target_ids));
    init_traj(&s1->motion, &s1->seedPos, &s1->targetPos, fval, 0.63f, 0, 3.0f, &s1->launchSpeed);

    s1->motion.bounce = 0.5f;
    s1->motion.friction = 0.5f;
    res = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_MODELS, 0);
    init_mdl(&s1->seedModel, &g_effect_root, &s1->seedMat, res);

    ego_task_init(&s1->task, seed_cannon_shot_task, s1);
    ego_task_push_back(&g_task_tag, &s1->task);

    s1->state = 0;

    ego_se_init(&g_shot_ses[1], &g_scene_root, &g_target_mat, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_shot_ses[1], 0);

    ego_se_init(&g_shot_ses[0], &g_scene_root, &s1->muzzleMat, &g_root_pos, g_effect_oef2, 2);
    ego_se_start(&g_shot_ses[0], 0);

    s1->elapsed = 0.0f;
}
