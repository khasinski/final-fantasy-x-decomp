#include "common.h"
#include "scene.h"
#include "scene_globals.h"

extern void seed_burst_seed_task(EgoTaskCall *);
extern void EgoVecThrow_init(void *);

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
