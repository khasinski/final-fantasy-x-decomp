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

extern u8 g_ovl_dat_7d0[];
extern EgoSe g_ovl_dat_2ff0[];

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
    ego_task_push_back((EgoTaskTag *)g_ovl_dat_750, &ctx->task);

    ego_vec_init(&ctx->v5a0, (EgoNode *)g_ovl_dat_768);
    call_32858(g_ovl_dat_7d0 + idx * 160, &ctx->v5a0.v.x);
    ctx->v5a0.v.w = 1.0f;

    ego_se_init(
        &g_ovl_dat_2ff0[idx], (EgoNode *)g_ovl_dat_768, (EgoStdMat *)g_ovl_dat_540,
        &ctx->v5a0, (struct Oef2Hdr *)g_ovl_ptr_370, 0
    );
    ego_se_start(&g_ovl_dat_2ff0[idx], 0);

    ctx->wB18 = idx;
    ctx->wB10 = 0;
    ctx->wB14 = 0;
}
