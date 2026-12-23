#include "p6_overlay.h"

extern void firaga_task(void);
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

typedef struct Ovl9130Chr Ovl9130Chr;
typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
    u8 pad3C[0x24];
    float f60, f64, f68, f6C;
} Ovl9130Light;

extern EgoTaskTag g_ovl_dat_9c0;
extern Ovl9130Chr g_ovl_dat_cb0;
extern u8 g_ovl_b_608;
extern EgoNode g_ovl_dat_9d8;
extern EgoStdMat g_ovl_dat_7b0;
extern EgoIVec g_ovl_dat_a60;
extern EgoPartRes *g_ovl_ptr_d94c;
extern EgoNode g_ovl_dat_9f8;
extern struct HeapMgr g_ovl_dat_d920;
extern void *g_ovl_ptr_5f0;
extern EgoSe g_ovl_dat_c40[2];
extern Ovl9130Light g_ovl_dat_d50;

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec pos;         /* 0x120 */
    EgoVec scl;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    int w2D0;           /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9130Eff;

static __inline__ void init_task(EgoTask *obj, void (*cb)(void), Ovl9130Eff *ctx) {
    struct { EgoTask *obj; void (*cb)(void); Ovl9130Eff *ctx; } m;
    m.obj = obj; m.cb = cb; m.ctx = ctx;
    EgoTask_init(&m);
}
static __inline__ void push_task(EgoTaskTag *tag, EgoListItm *link) {
    EgoTaskArg m;
    m.task = tag; m.link = link;
    EgoTaskTag_push_back(&m);
}
static __inline__ void init_chr(Ovl9130Chr *obj, EgoNode *parent, int id, u8 flags) {
    struct { Ovl9130Chr *obj; EgoNode *parent; int id; u8 flags; } m;
    m.obj = obj; m.parent = parent; m.id = id; m.flags = flags;
    fn_ovl_3258(&m);
}
static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_6cb0(&m);
}
static __inline__ void get_chr_pos(Ovl9130Chr *obj, EgoFloat4 *out, int mode) {
    struct { Ovl9130Chr *obj; EgoFloat4 *out; int mode; } m;
    m.obj = obj; m.out = out; m.mode = mode;
    fn_ovl_2fb8(&m);
}
static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    fn_ovl_9420(&m);
}
static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    fn_ovl_b580(&m);
}
static __inline__ void init_se(EgoSe *obj, EgoNode *parent, EgoStdMat *frame, EgoVec *pos, void *res, int idx) {
    struct { EgoSe *obj; EgoNode *parent; EgoStdMat *frame; EgoVec *pos; void *res; int idx; } m;
    m.obj = obj; m.parent = parent; m.frame = frame; m.pos = pos; m.res = res; m.idx = idx;
    fn_ovl_ad10(&m);
}
static __inline__ void play_se(EgoSe *obj, int delay) {
    struct { EgoSe *obj; int delay; } m;
    m.obj = obj; m.delay = delay;
    fn_ovl_acd8(&m);
}
static __inline__ void init_bg(Ovl9130Light *obj, EgoNode *parent) {
    struct { Ovl9130Light *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_5ff8(&m);
}
static __inline__ void fade_bg(Ovl9130Light *obj, int mode, float rate) {
    struct { Ovl9130Light *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void firaga_start(Ovl9130Eff *eff) {
    init_task(&eff->task, firaga_task, eff);
    push_task(&g_ovl_dat_9c0, &eff->task.link);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    init_chr(&g_ovl_dat_cb0, &g_ovl_dat_9d8, g_ovl_b_608, 0);

    init_vec(&eff->pos, &g_ovl_dat_9d8);
    get_chr_pos(&g_ovl_dat_cb0, &eff->pos.v, 0);

    init_vec(&eff->scl, &g_ovl_dat_9d8);
    eff->scl.v.x = 1.0f;
    eff->scl.v.y = 1.0f;
    eff->scl.v.z = 1.0f;
    eff->scl.v.w = 0.9f;
    init_mat(&eff->mat, &g_ovl_dat_9d8, &g_ovl_dat_7b0, &eff->pos, &g_ovl_dat_a60, &eff->scl);

    init_part(&eff->part, &g_ovl_dat_9f8, &eff->mat, g_ovl_ptr_d94c, &g_ovl_dat_d920, 0);

    init_se(&g_ovl_dat_c40[0], &g_ovl_dat_9d8, &eff->mat, &eff->pos, g_ovl_ptr_5f0, 0);

    init_se(&g_ovl_dat_c40[1], &g_ovl_dat_9d8, &eff->mat, &eff->pos, g_ovl_ptr_5f0, 1);
    play_se(&g_ovl_dat_c40[1], 0);

    init_bg(&g_ovl_dat_d50, &g_ovl_dat_9f8);

    g_ovl_dat_d50.f30 = g_ovl_dat_d50.f60 = 0.5f;
    g_ovl_dat_d50.f38 = g_ovl_dat_d50.f64 = g_ovl_dat_d50.f68 = g_ovl_dat_d50.f6C = 1.0f / 3.0f;
    g_ovl_dat_d50.f34 = 1.0f / 3.0f;
    fade_bg(&g_ovl_dat_d50, 0, 0.1f);
}
