#include "p6_overlay.h"

extern void fn_ovl_1788(void);
extern void EgoTask_init(void *msg);
extern void EgoTaskTag_push_back(void *msg);
extern void fn_ovl_3258(void *msg);
extern void fn_ovl_6cb0(void *msg);
extern void fn_ovl_2fb8(void *msg);
extern void fn_ovl_9420(void *msg);
extern void fn_ovl_b580(void *msg);
extern void fn_ovl_ad10(void *msg);
extern void fn_ovl_acd8(void *msg);
extern void fn_ovl_5ff8(void *msg);
extern void EgoBgVal_start_fade(void *msg);

extern EgoNode g_ovl_dat_9c0;
extern u8 g_ovl_dat_cb0[];
extern u8 g_ovl_b_608;
extern EgoNode g_ovl_dat_9d8;
extern EgoStdMat g_ovl_dat_7b0;
extern EgoIVec g_ovl_dat_a60;
extern EgoPartRes *g_ovl_ptr_d94c;
extern EgoNode g_ovl_dat_9f8;
extern struct HeapMgr g_ovl_dat_d920;
extern void *g_ovl_ptr_5f0;
extern EgoSe g_ovl_dat_c40[2];
extern EgoVec g_ovl_dat_720;
extern u8 g_ovl_dat_d50[];

typedef struct {
    EgoTask task;           /* 0x000 */
    u8 pad18[8];
    EgoNdPart b20;          /* 0x020 */
    EgoVec b120;            /* 0x120 (v at 0x140..0x14C) */
    EgoVec b150;            /* 0x150 (v at 0x170..0x17C) */
    EgoStdMat b180;         /* 0x180 */
    int w2D0;               /* 0x2D0 */
    u16 h2D4;               /* 0x2D4 */
} Ovl9130Eff;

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

static __inline__ void call_3258(void *a, EgoNode *b, int c, u8 d) {
    struct {
        void *a;
        EgoNode *b;
        int c;
        u8 d;
    } m;
    m.a = a;
    m.b = b;
    m.c = c;
    m.d = d;
    fn_ovl_3258(&m);
}

static __inline__ void call_EgoVec_init(EgoVec *obj, EgoNode *parent) {
    struct {
        EgoVec *obj;
        EgoNode *parent;
    } m;
    m.obj = obj;
    m.parent = parent;
    fn_ovl_6cb0(&m);
}

static __inline__ void call_2fb8(void *a, float *b, int c) {
    struct {
        void *a;
        float *b;
        int c;
    } m;
    m.a = a;
    m.b = b;
    m.c = c;
    fn_ovl_2fb8(&m);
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
    fn_ovl_9420(&m);
}

static __inline__ void call_EgoNdPart_init(
    EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform,
    EgoPartRes *res, struct HeapMgr *heap, int idx
) {
    EgoPartArg m;
    m.obj = obj;
    m.parent = parent;
    m.transform = transform;
    m.res = res;
    m.heap = heap;
    m.idx = idx;
    fn_ovl_b580(&m);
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
    fn_ovl_ad10(&m);
}

static __inline__ void call_EgoSe_play(EgoSe *obj, int val) {
    struct {
        EgoSe *obj;
        int val;
    } m;
    m.obj = obj;
    m.val = val;
    fn_ovl_acd8(&m);
}

static __inline__ void call_5ff8(void *obj, EgoNode *parent) {
    struct {
        void *obj;
        EgoNode *parent;
    } m;
    m.obj = obj;
    m.parent = parent;
    fn_ovl_5ff8(&m);
}

static __inline__ void call_EgoBgVal_start_fade(void *obj, int mode, float speed) {
    struct {
        void *obj;
        int mode;
        float speed;
    } m;
    m.obj = obj;
    m.mode = mode;
    m.speed = speed;
    EgoBgVal_start_fade(&m);
}

void OVL_9130_FUNC(Ovl9130Eff *eff) {
    call_EgoTask_init(&eff->task, fn_ovl_1788, eff);
    call_EgoTaskTag_push_back(&g_ovl_dat_9c0, &eff->task);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    call_3258(g_ovl_dat_cb0, &g_ovl_dat_9d8, g_ovl_b_608, 0);

#ifdef OVL_9130_2FB8_EARLY
    call_2fb8(g_ovl_dat_cb0, &eff->b150.v.x, 0);
#endif

    call_EgoVec_init(&eff->b150, &g_ovl_dat_9d8);

#if !defined(OVL_9130_2FB8_AFTER) && !defined(OVL_9130_2FB8_EARLY)
    call_2fb8(g_ovl_dat_cb0, &eff->b150.v.x, 0);
#endif

    call_EgoVec_init(&eff->b120, &g_ovl_dat_9d8);
    eff->b120.v.x = 1.0f;
    eff->b120.v.y = 1.0f;
    eff->b120.v.z = 1.0f;
    eff->b120.v.w = OVL_9130_F1;
    call_EgoStdMat_init(
        &eff->b180, &g_ovl_dat_9d8, &g_ovl_dat_7b0,
        &eff->b150, &g_ovl_dat_a60, &eff->b120
    );

#ifdef OVL_9130_2FB8_AFTER
    call_2fb8(g_ovl_dat_cb0, &eff->b150.v.x, 0);
#endif

    call_EgoNdPart_init(
        &eff->b20, &g_ovl_dat_9f8, &eff->b180,
        g_ovl_ptr_d94c, &g_ovl_dat_d920, 0
    );

#ifdef OVL_9130_SINGLE_AD10
    call_EgoSe_init(&g_ovl_dat_c40[0], &g_ovl_dat_9d8, &eff->b180, &g_ovl_dat_720, g_ovl_ptr_5f0, 0);
    call_EgoSe_play(&g_ovl_dat_c40[0], 0);
#else
    call_EgoSe_init(&g_ovl_dat_c40[0], &g_ovl_dat_9d8, &eff->b180, &g_ovl_dat_720, g_ovl_ptr_5f0, 0);
    call_EgoSe_play(&g_ovl_dat_c40[0], 0);

    call_EgoSe_init(&g_ovl_dat_c40[1], &g_ovl_dat_9d8, &eff->b180, &g_ovl_dat_720, g_ovl_ptr_5f0, 1);
    call_EgoSe_play(&g_ovl_dat_c40[1], 0);
#endif

#ifdef OVL_9130_HAS_TAIL
    call_5ff8(g_ovl_dat_d50, &g_ovl_dat_9f8);

    *(float *)(g_ovl_dat_d50 + 108) = 0.5f;
    *(float *)(g_ovl_dat_d50 + 104) = 0.5f;
    *(float *)(g_ovl_dat_d50 + 100) = 0.5f;
    *(float *)(g_ovl_dat_d50 + 96) = 0.5f;
    *(float *)(g_ovl_dat_d50 + 56) = 0.5f;
    *(float *)(g_ovl_dat_d50 + 52) = 0.5f;
    *(float *)(g_ovl_dat_d50 + 48) = 0.5f;

    call_EgoBgVal_start_fade(g_ovl_dat_d50, 0, 0.1f);
#endif
}
