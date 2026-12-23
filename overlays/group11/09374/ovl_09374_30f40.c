#include "ego_init.h"
#include "externs.h"

typedef struct {
    EgoTask task;
    u8 pad18[0x588];
    EgoVec v5a0;        /* 0x5A0 (1440; v at 1472, v.w at 1484) */
    u8 pad5d0[0x540];
    int wB10;           /* 0xB10 (2832) */
    int wB14;           /* 0xB14 (2836) */
    int wB18;           /* 0xB18 (2840) */
} Obj30F40;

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

void boss_fire_burst_start(Obj30F40 *ctx, int idx) {
    ego_task_init(&ctx->task, boss_fire_burst_task, ctx);
    ego_task_push_back((EgoTaskTag *)g_task_tag, &ctx->task);

    ego_vec_init(&ctx->v5a0, (EgoNode *)g_scene_root);
    call_32858(g_target_ego_chrs + idx * 160, &ctx->v5a0.v.x);
    ctx->v5a0.v.w = 1.0f;

    ego_se_init(
        &g_target_ses[idx], (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat,
        &ctx->v5a0, (struct Oef2Hdr *)g_effect_oef2, 0
    );
    ego_se_start(&g_target_ses[idx], 0);

    ctx->wB18 = idx;
    ctx->wB10 = 0;
    ctx->wB14 = 0;
}
