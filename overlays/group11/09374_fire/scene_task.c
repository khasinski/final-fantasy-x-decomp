/* Effect 09374 (Fire 6039): the scene task, run once per frame. It takes the hits of the command in random order and
 * starts a burst for each on its target, one after another. A burst is a task of its own (burst.c): four
 * fire particles at slightly random places around the target, the damage together with the third. */
#include "scene.h"
#include "shared/ego/fire_heap_resources.h"
#include "shared/ego/api.h"

extern void boss_fire_burst_start(BossFireBurstCtx *ctx, int idx);

extern int g_effect_id;
extern BossFireBurstCtx g_target_burst_tasks[];
extern int g_target_group_count;

static __inline__ void ego_tgts64_init_random(EgoTgts64 *group, EgoNode *parent, int sourceId, int context, u8 flags) {
    EgoTgtsInit64 m;
    m.group = group;
    m.parent = parent;
    m.sourceId = sourceId;
    m.context = context;
    m.flags = flags;
    EgoTgts64_init_random(&m);
}

void boss_fire_scene_task(EgoTaskCall *arg) {
    BossFireSceneState *ctx = (BossFireSceneState *)arg->context;

    ctx->elapsed += 1.0f / 30.0f;
    ctx->phaseTime += 1.0f / 30.0f;
    ctx->timer += 1;

    switch (ctx->state) {
    case 0:
        ego_tgts64_init_random(&g_target_group, &g_scene_root, g_effect_id, 0, 1);
        ctx->state = 10;
        ctx->nextIdx = 0;
    case 10:
        ctx->timer = 25;
        ctx->state += 1;
        ctx->launched = 0;
    case 11:
        if (ctx->timer < 26) {
            break;
        }
        boss_fire_burst_start(&g_target_burst_tasks[ctx->nextIdx], ctx->nextIdx);
        {
            int *nextIdx = &ctx->nextIdx;
            int *launched = &ctx->launched;
            *nextIdx += 1;
            *launched += 1;
            if (*launched >= g_target_group_count) {
                ctx->state = 10000;
            }
        }
        ctx->timer = 0;
        break;
    case 10000:
        ego_task_unlink(arg->task);
        break;
    }
    ctx->timer += 1;
}
