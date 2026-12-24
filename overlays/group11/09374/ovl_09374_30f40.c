#include "scene.h"
#include "externs.h"

extern void boss_fire_burst_task(EgoTaskCall *);
extern void fn_ovl_32858(void *msg);

extern u8 g_target_ego_chrs[];
extern EgoSe g_target_ses[];

static __inline__ void call_32858(void *a, float *b) {
    struct {
        void *a;
        float *b;
    } m;
    m.a = a;
    m.b = b;
    fn_ovl_32858(&m);
}

void boss_fire_burst_start(BossFireBurstCtx *ctx, int idx) {
    ego_task_init(&ctx->task, boss_fire_burst_task, ctx);
    ego_task_push_back((EgoTaskTag *)g_task_tag, &ctx->task);

    ego_vec_init(&ctx->basePos, (EgoNode *)g_scene_root);
    call_32858(g_target_ego_chrs + idx * 160, &ctx->basePos.v.x);
    ctx->basePos.v.w = 1.0f;

    ego_se_init(
        &g_target_ses[idx], (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat,
        &ctx->basePos, (struct Oef2Hdr *)g_effect_oef2, 0
    );
    ego_se_start(&g_target_ses[idx], 0);

    ctx->idx = idx;
    ctx->time = 0.0f;
    ctx->step = 0;
}
