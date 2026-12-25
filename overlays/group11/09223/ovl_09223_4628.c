#include "common.h"
#include "ego_init.h"

extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoVec g_seed_scale;
extern EgoIVec g_seed_rot;

extern void seed_burst_seed_task(EgoTaskCall *);
extern void EgoVecThrow_init(void *);

typedef struct {
    EgoTask task;        /* 0x000 */
    float elapsed;       /* 0x018 */
    s16 state;           /* 0x01C */
    s16 isFinal;         /* 0x01E */
    u8 pad020[0x30];
    EgoVec pos;          /* 0x050 (v at 0x070) */
    EgoStdMat mat;       /* 0x080 */
    u8 throwNode[0x40];  /* 0x1D0 */
    EgoFloat4 targetPos; /* 0x210 */
} SeedBurstSeed;

static __inline__ void ego_vec_throw_init(void *obj, EgoVec *pos, void *target, float speed, float accel, s32 flags)
{
    struct { void *obj; EgoVec *pos; void *target; float speed; float accel; s32 flags; } m;
    m.obj = obj;
    m.pos = pos;
    m.target = target;
    m.speed = speed;
    m.accel = accel;
    m.flags = flags;
    EgoVecThrow_init(&m);
}

void seed_burst_seed_start(SeedBurstSeed *seed, void *startPos, void *targetPos, s32 isFinal)
{
    EgoVec *pos = &seed->pos;

    ego_task_init(&seed->task, seed_burst_seed_task, seed);
    ego_task_push_back(&g_task_tag, &seed->task);

    seed->state = 0;
    seed->elapsed = 0.0f;
    sceVu0CopyVector(&seed->targetPos, targetPos);

    ego_vec_init(pos, &g_scene_root);
    sceVu0CopyVector(&pos->v, startPos);

    ego_std_mat_init(&seed->mat, &g_scene_root, &g_root_mat, pos, &g_seed_rot, &g_seed_scale);
    ego_vec_throw_init(seed->throwNode, pos, targetPos, 15.0f, 0.05f, 0);

    seed->isFinal = isFinal;
}
