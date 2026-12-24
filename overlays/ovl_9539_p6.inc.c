#include "ego_init.h"

extern void ego_multi_hit_strike_task(EgoTaskCall *);
extern void fn_ovl_8558(void *msg);
extern void fn_ovl_4860(void *msg);
extern void fn_ovl_96e0(void *msg);
extern void fn_ovl_b840(void *msg);
extern void fn_ovl_afd0(void *msg);
extern void fn_ovl_af98(void *msg);
extern void fn_sys_1c5e90(void *a0, void *a1, int a2);
extern float fn_sys_1aced8(void);

extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_effect_root;
extern EgoPartRes *g_particle_cfg;
extern struct HeapMgr g_particle_heap_mgr;
extern void *g_effect_oef2;
extern void *g_caster_id;

typedef struct {
    EgoTask task;           /* 0x000 */
    u8 pad18[8];
    EgoNdPart b20;          /* 0x020 (32) */
    EgoVec pos;             /* 0x120 (288; v at 320) */
    EgoVec scale;           /* 0x150 (336; v at 368..380) */
    EgoStdMat transform;    /* 0x180 (384) */
    int w2D0;               /* 0x2D0 (720) */
    float f2D4;             /* 0x2D4 (724) */
    int w2D8;               /* 0x2D8 (728) */
    int w2DC;               /* 0x2DC (732) */
    u8 *p2E0;               /* 0x2E0 (736) */
    EgoSe se;               /* 0x2E4 (740) */
} Ovl9539Eff;

static __inline__ void call_EgoVec_init(EgoVec *obj, EgoNode *parent) {
    struct {
        EgoVec *obj;
        EgoNode *parent;
    } m;
    m.obj = obj;
    m.parent = parent;
    fn_ovl_8558(&m);
}

static __inline__ void call_4860(u8 *arg1, float *out, int flag) {
    struct {
        u8 *arg1;
        float *out;
        int flag;
    } m;
    m.arg1 = arg1;
    m.out = out;
    m.flag = flag;
    fn_ovl_4860(&m);
}

static __inline__ void call_EgoStdMat_init(
    EgoStdMat *obj, EgoNode *ring, EgoStdMat *parent,
    EgoVec *pos, EgoIVec *rot, EgoVec *scl
) {
    struct {
        EgoStdMat *obj;
        EgoNode *ring;
        EgoStdMat *parent;
        EgoVec *pos;
        EgoIVec *rot;
        EgoVec *scl;
    } m;
    m.obj = obj;
    m.ring = ring;
    m.parent = parent;
    m.pos = pos;
    m.rot = rot;
    m.scl = scl;
    fn_ovl_96e0(&m);
}

static __inline__ void call_EgoNdPart_init(
    EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform,
    EgoPartRes *res, struct HeapMgr *heap, void *idx
) {
    struct {
        EgoNdPart *obj;
        EgoNode *parent;
        EgoStdMat *transform;
        EgoPartRes *res;
        struct HeapMgr *heap;
        void *idx;
    } m;
    m.obj = obj;
    m.parent = parent;
    m.transform = transform;
    m.res = res;
    m.heap = heap;
    m.idx = idx;
    fn_ovl_b840(&m);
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
    fn_ovl_afd0(&m);
}

static __inline__ void call_EgoSe_play(EgoSe *obj, int val) {
    struct {
        EgoSe *obj;
        int val;
    } m;
    m.obj = obj;
    m.val = val;
    fn_ovl_af98(&m);
}

void OVL_9539_FUNC(Ovl9539Eff *ctx, u8 *arg1, float farg) {
    ego_task_init(&ctx->task, ego_multi_hit_strike_task, ctx);
    ego_task_push_back(&g_task_tag, &ctx->task);

    call_EgoVec_init(&ctx->pos, &g_scene_root);
    call_4860(arg1, &ctx->pos.v.x, 0);

    call_EgoVec_init(&ctx->scale, &g_scene_root);
    ctx->scale.v.x = 1.0f;
    ctx->scale.v.y = 1.0f;
    ctx->scale.v.z = 1.0f;
    ctx->scale.v.w = farg * OVL_9539_SCALE;
    call_EgoStdMat_init(
        &ctx->transform, &g_scene_root, &g_root_mat,
        &ctx->pos, &g_root_rot, &ctx->scale
    );

    call_EgoNdPart_init(
        &ctx->b20, &g_effect_root, &ctx->transform,
        g_particle_cfg, &g_particle_heap_mgr, OVL_9539_M5
    );

    call_EgoSe_init(&ctx->se, &g_scene_root, &g_root_mat, &ctx->pos, g_effect_oef2, 0);
    call_EgoSe_play(&ctx->se, 0);

#ifndef OVL_9539_NO_SYS_CALL
    fn_sys_1c5e90(g_caster_id, *(void **)(arg1 + 84), 32);
#endif

    ctx->pos.v.x += (fn_sys_1aced8() - 0.99f) * 10.0f + (-5.0f);
    ctx->pos.v.y += (fn_sys_1aced8() - 0.99f) * 4.0f + (-2.0f);
    ctx->pos.v.z += (fn_sys_1aced8() - 0.99f) * 10.0f + (-5.0f);

    ctx->f2D4 = farg;
    ctx->p2E0 = arg1;
    ctx->w2D0 = 0;
    ctx->w2D8 = 0;
    ctx->w2DC = 0;
}
