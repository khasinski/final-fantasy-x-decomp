#include "p6_overlay.h"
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

extern void boss_fire_burst_task(void);
extern void EgoTask_init(void *msg);
extern void EgoTaskTag_push_back(void *msg);
extern void fn_ovl_32858(void *msg);
extern void fn_ovl_38348(void *msg);
extern void fn_ovl_38310(void *msg);

extern u8 g_ovl_dat_7d0[];
extern EgoSe g_ovl_dat_2ff0[];

static __inline__ void call_EgoTask_init(EgoTask *obj, void (*fn)(void), void *work) {
    struct {
        EgoTask *obj;
        void (*fn)(void);
        void *work;
    } m;
    m.obj = obj;
    m.fn = fn;
    m.work = work;
    EgoTask_init(&m);
}

static __inline__ void call_EgoTaskTag_push_back(EgoNode *tag, EgoTask *task) {
    struct {
        EgoNode *tag;
        EgoTask *task;
    } m;
    m.tag = tag;
    m.task = task;
    EgoTaskTag_push_back(&m);
}

static __inline__ void call_EgoVec_init(EgoVec *obj, EgoNode *parent) {
    struct {
        EgoVec *obj;
        EgoNode *parent;
    } m;
    m.obj = obj;
    m.parent = parent;
    fn_ovl_358d0(&m);
}

static __inline__ void call_32858(void *a, float *b) {
    struct {
        void *a;
        float *b;
    } m;
    m.a = a;
    m.b = b;
    fn_ovl_32858(&m);
}

static __inline__ void call_EgoSe_init(
    EgoSe *obj, EgoNode *ring, EgoStdMat *frame, EgoVec *pos, void *se, int idx
) {
    struct {
        EgoSe *obj;
        EgoNode *ring;
        EgoStdMat *frame;
        EgoVec *pos;
        void *se;
        int idx;
    } m;
    m.obj = obj;
    m.ring = ring;
    m.frame = frame;
    m.pos = pos;
    m.se = se;
    m.idx = idx;
    fn_ovl_38348(&m);
}

static __inline__ void call_EgoSe_play(EgoSe *obj, int val) {
    struct {
        EgoSe *obj;
        int val;
    } m;
    m.obj = obj;
    m.val = val;
    fn_ovl_38310(&m);
}

void boss_fire_burst_start(Obj30F40 *ctx, int idx) {
    call_EgoTask_init(&ctx->task, boss_fire_burst_task, ctx);
    call_EgoTaskTag_push_back((EgoNode *)g_ovl_dat_750, &ctx->task);

    call_EgoVec_init(&ctx->v5a0, (EgoNode *)g_ovl_dat_768);
    call_32858(g_ovl_dat_7d0 + idx * 160, &ctx->v5a0.v.x);
    ctx->v5a0.v.w = 1.0f;

    call_EgoSe_init(
        &g_ovl_dat_2ff0[idx], (EgoNode *)g_ovl_dat_768, (EgoStdMat *)g_ovl_dat_540,
        &ctx->v5a0, g_ovl_ptr_370, 0
    );
    call_EgoSe_play(&g_ovl_dat_2ff0[idx], 0);

    ctx->wB18 = idx;
    ctx->wB10 = 0;
    ctx->wB14 = 0;
}
