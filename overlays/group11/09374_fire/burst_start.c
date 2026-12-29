#include "scene.h"
#include "shared/ego/fire_heap_resources.h"

extern void boss_fire_burst_task(EgoTaskCall *);
extern void EgoChr_get_optpos17_thunk(void *msg);

extern EgoChr g_target_ego_chrs[];
extern EgoSe g_target_ses[];

static __inline__ void get_target_optpos17(EgoChr *a, float *b) {
    struct {
        EgoChr *a;
        float *b;
    } m;
    m.a = a;
    m.b = b;
    EgoChr_get_optpos17_thunk(&m);
}

void boss_fire_burst_start(BossFireBurstCtx *ctx, int idx) {
    ego_task_init(&ctx->task, boss_fire_burst_task, ctx);
    ego_task_push_back(&g_task_tag, &ctx->task);

    ego_vec_init(&ctx->basePos, &g_scene_root);
    get_target_optpos17(&g_target_ego_chrs[idx], &ctx->basePos.v.x);
    ctx->basePos.v.w = 1.0f;

    ego_se_init(
        &g_target_ses[idx], &g_scene_root, &g_root_mat,
        &ctx->basePos, g_effect_oef2, 0
    );
    ego_se_start(&g_target_ses[idx], 0);

    ctx->idx = idx;
    ctx->time = 0.0f;
    ctx->step = 0;
}
