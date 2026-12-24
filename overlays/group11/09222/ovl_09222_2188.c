/* PAL 0x01B02188, container 09222 (1,016 B). */
#include "ego_init.h"
#include "ovl_resident.h"

typedef int int128 __attribute__((mode(TI)));

typedef struct {
    EgoNdPart part000;      /* 0x000 */
    EgoVec pos100;          /* 0x100 */
    EgoVec scl130;          /* 0x130 */
    EgoStdMat mat160;       /* 0x160 */
    EgoTask task2B0;        /* 0x2B0 */
    u8 mdl2C8[0x28];        /* 0x2C8 */
    EgoVec pos2F0;          /* 0x2F0 */
    EgoVec scl320;          /* 0x320 */
    EgoIVec rot350;         /* 0x350 */
    EgoIVec spin380;        /* 0x380 */
    EgoStdMat mat3B0;       /* 0x3B0 */
    u8 traj500[0x30];       /* 0x500 */
    float f530;             /* 0x530 */
    float f534;             /* 0x534 */
    u8 pad538[0x18];        /* 0x538 */
    EgoFloat4 dst550;       /* 0x550 */
    s16 state560;           /* 0x560 */
    u8 pad562[0x2BE];       /* 0x562 */
    s32 timer820;           /* 0x820 */
    u8 f824[4];             /* 0x824 */
} SeedCannonShot;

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
extern void EgoAddIVec_init(void *);
extern void func_01B0C360(void *);

static __inline__ void init_spin(EgoIVec *obj, EgoIVec *target)
{
    struct { EgoIVec *obj; EgoIVec *target; } m;
    m.obj = obj;
    m.target = target;
    EgoAddIVec_init(&m);
}

static __inline__ void init_traj(
    void *obj, EgoVec *pos, EgoFloat4 *dst, float ground, float f4, s32 w5, float f6, void *out
)
{
    struct {
        void *obj;
        EgoVec *pos;
        EgoFloat4 *dst;
        float ground;
        float f4;
        s32 w5;
        float f6;
        void *out;
    } m;
    m.obj = obj;
    m.pos = pos;
    m.dst = dst;
    m.ground = ground;
    m.f4 = f4;
    m.w5 = w5;
    m.f6 = f6;
    m.out = out;
    EgoTrwGdHit_init(&m);
}

static __inline__ void init_mdl(void *obj, EgoNode *parent, EgoStdMat *mat, void *res)
{
    struct { void *obj; EgoNode *parent; EgoStdMat *mat; void *res; } m;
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

    ego_vec_init(&s1->pos100, &g_scene_root);
    v0[0] = 0.0f;
    v0[1] = -7.5f;
    v0[2] = -10.0f;
    v0[3] = 1.0f;
    sceVu0ApplyMatrix(&s1->pos100.v, g_caster_world_mtx, v0);

    ego_vec_init(&s1->scl130, &g_scene_root);
    s1->scl130.v.x = 1.0f;
    s1->scl130.v.y = 1.0f;
    s1->scl130.v.z = 1.0f;
    s1->scl130.v.w = 0.6f;

    ego_std_mat_init(&s1->mat160, &g_scene_root, &g_root_mat, &s1->pos100, &g_caster_ang, &s1->scl130);
    ego_part_init(&s1->part000, &g_effect_root, &s1->mat160, g_particle_cfg, &g_particle_heap_mgr, 1);

    ego_vec_init(&s1->pos2F0, &g_scene_root);
    *(int128 *)&s1->pos2F0.v = *(int128 *)&s1->pos100.v;

    ego_vec_init(&s1->scl320, &g_scene_root);
    s1->scl320.v.x = 1.0f;
    s1->scl320.v.y = 1.0f;
    s1->scl320.v.z = 1.0f;
    s1->scl320.v.w = 0.002f;

    ego_ivec_init(&s1->rot350, &g_scene_root);
    *(unsigned long *)&s1->rot350.v.x = 0;
    *(unsigned long *)&s1->rot350.v.z = 0;

    init_spin(&s1->spin380, &s1->rot350);
    s1->spin380.v.x = 0x2000;
    s1->spin380.v.y = 0x1000;
    *(unsigned long *)&s1->spin380.v.z = 0;

    ego_std_mat_init(&s1->mat3B0, &g_scene_root, &g_root_mat, &s1->pos2F0, &s1->rot350, &s1->scl320);

    sceVu0CopyVector(&s1->dst550, &g_target_pos_vec);
    fval = Ch_GetJimen(MsGetChrHandle(g_target_ids));
    init_traj(s1->traj500, &s1->pos2F0, &s1->dst550, fval, 0.63f, 0, 3.0f, s1->f824);

    s1->f530 = 0.5f;
    s1->f534 = 0.5f;
    res = op_oef2_a_get(g_effect_oef2, 4, 0);
    init_mdl(s1->mdl2C8, &g_effect_root, &s1->mat3B0, res);

    ego_task_init(&s1->task2B0, seed_cannon_shot_task, s1);
    ego_task_push_back(&g_task_tag, &s1->task2B0);

    s1->state560 = 0;

    ego_se_init(&g_shot_ses[1], &g_scene_root, &g_target_mat, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_shot_ses[1], 0);

    ego_se_init(&g_shot_ses[0], &g_scene_root, &s1->mat160, &g_root_pos, g_effect_oef2, 2);
    ego_se_start(&g_shot_ses[0], 0);

    s1->timer820 = 0;
}
