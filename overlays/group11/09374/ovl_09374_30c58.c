#include "p6_overlay.h"
#include "externs.h"

extern int fn_sys_1c5e90(void *a0, void *a1, int a2);
extern void fn_sys_2dd0b0(void *a0, void *a1);
extern float fn_sys_1aced8(void);
extern void fn_ovl_36a58(void *msg);
extern void fn_ovl_38bb8(void *msg);

extern float g_ovl_times_378[];
extern void *g_ovl_ptr_38c;
extern EgoIVec g_ovl_dat_510;

typedef struct {
    EgoTask task;       /* 0x000 */
    u8 pad18[8];
    EgoNdPart parts[4]; /* 0x020 (32..1056) */
    EgoVec pos[4];      /* 0x420 (1056..1248) */
    EgoVec scl[4];      /* 0x4E0 (1248..1440) */
    EgoVec basePos;     /* 0x5A0 (1440..1488) */
    EgoStdMat mats[4];  /* 0x5D0 (1488..2832) */
    float time;         /* 0xB10 (2832) */
    int step;           /* 0xB14 (2836) */
    int idx;            /* 0xB18 (2840) */
} BossFireBurstCtx;

static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_358d0(&m);
}

static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    fn_ovl_36a58(&m);
}

static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    fn_ovl_38bb8(&m);
}

static __inline__ void unlink_item(EgoListItm *item) {
    EgoListItm *m = item;
    EgoListItm_unlink(&m);
}

void boss_fire_burst_task(void **arg) {
    BossFireBurstCtx *ctx = (BossFireBurstCtx *)arg[1];
    float t;

    t = ctx->time + (1.0f / 30.0f);
    ctx->time = t;
    if (t >= g_ovl_times_378[ctx->step]) {
        if (ctx->step == 2) {
            u8 *p7b0 = g_ovl_dat_7b0;
            fn_sys_1c5e90(g_ovl_ptr_38c, *(void **)(p7b0 + ctx->idx * 160 + 116), 0);
        }

        init_vec(&ctx->pos[ctx->step], (EgoNode *)g_ovl_dat_768);
        fn_sys_2dd0b0(&ctx->pos[ctx->step].v, &ctx->basePos.v);

        ctx->pos[ctx->step].v.x += (fn_sys_1aced8() - 1.0f) * 8.0f - 4.0f;
        ctx->pos[ctx->step].v.y += 2.5f - (fn_sys_1aced8() - 1.0f) * 7.0f;
        ctx->pos[ctx->step].v.z += (fn_sys_1aced8() - 1.0f) * 8.0f - 4.0f;
        ctx->pos[ctx->step].v.w = 1.0f;

        init_vec(&ctx->scl[ctx->step], (EgoNode *)g_ovl_dat_768);
        ctx->scl[ctx->step].v.x = 1.0f;
        ctx->scl[ctx->step].v.y = 1.0f;
        ctx->scl[ctx->step].v.z = 1.0f;
        ctx->scl[ctx->step].v.w = (fn_sys_1aced8() - 1.0f) * 0.6f + 0.9f;

        init_mat(&ctx->mats[ctx->step], (EgoNode *)g_ovl_dat_768, (EgoStdMat *)g_ovl_dat_540, &ctx->pos[ctx->step], &g_ovl_dat_510, &ctx->scl[ctx->step]);
        init_part(&ctx->parts[ctx->step], (EgoNode *)g_ovl_dat_788, &ctx->mats[ctx->step], (EgoPartRes *)g_ovl_ptr_3af7c, (struct HeapMgr *)g_ovl_dat_3af50, 0);

        ctx->step += 1;
        if (ctx->step >= 4) {
            unlink_item((EgoListItm *)arg[0]);
        }
    }
}
