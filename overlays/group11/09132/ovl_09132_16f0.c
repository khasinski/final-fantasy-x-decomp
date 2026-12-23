#include "p6_overlay.h"

extern void ego_multi_hit_strike_damage_fade_task_05s(void);
extern void EgoTask_init(void *msg);
extern void EgoTaskTag_push_back(void *msg);
extern void fn_ovl_2c88(void *msg);
extern void fn_ovl_5a28(void *msg);
extern void fn_ovl_6bb0(void *msg);
extern int ego_chr_is_flying(int);
extern void fn_ovl_29e8(void *msg);
extern void fn_ovl_8d10(void *msg);
extern void fn_ovl_84a0(void *msg);
extern void fn_ovl_8468(void *msg);
extern void fn_ovl_5e90(void *msg);
extern void EgoBgVal_start_fade(void *msg);

typedef struct Ovl9132Chr Ovl9132Chr;
typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
    u8 pad3C[0x24];
    float f60, f64, f68, f6C;
} Ovl9132Light;

extern EgoTaskTag g_ovl_dat_850;
extern EgoNode g_ovl_dat_868;
extern Ovl9132Chr g_ovl_dat_920;
extern u8 g_ovl_b_4a0;
extern EgoStdMat g_ovl_dat_640;
extern EgoIVec g_ovl_dat_610;
extern EgoNode g_ovl_dat_888;
extern EgoPartRes *g_ovl_ptr_b0dc;
extern struct HeapMgr g_ovl_dat_b0b0;
extern void *g_ovl_ptr_488;
extern EgoSe g_ovl_dat_8a8;
extern EgoVec g_ovl_dat_5b0;
extern Ovl9132Light g_ovl_dat_d50;

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec scl;         /* 0x120 */
    EgoVec pos;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    int w2D0;           /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9124Eff_09132_16f0;

static __inline__ void init_task(EgoTask *obj, void (*cb)(void), Ovl9124Eff_09132_16f0 *ctx) {
    struct { EgoTask *obj; void (*cb)(void); Ovl9124Eff_09132_16f0 *ctx; } m;
    m.obj = obj; m.cb = cb; m.ctx = ctx;
    EgoTask_init(&m);
}
static __inline__ void push_task(EgoTaskTag *tag, EgoListItm *link) {
    EgoTaskArg m;
    m.task = tag; m.link = link;
    EgoTaskTag_push_back(&m);
}
static __inline__ void init_chr(Ovl9132Chr *obj, EgoNode *parent, int id, u8 flags) {
    struct { Ovl9132Chr *obj; EgoNode *parent; int id; u8 flags; } m;
    m.obj = obj; m.parent = parent; m.id = id; m.flags = flags;
    fn_ovl_2c88(&m);
}
static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_5a28(&m);
}
static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    fn_ovl_6bb0(&m);
}
static __inline__ void get_chr_pos(Ovl9132Chr *obj, EgoFloat4 *out, int mode) {
    struct { Ovl9132Chr *obj; EgoFloat4 *out; int mode; } m;
    m.obj = obj; m.out = out; m.mode = mode;
    fn_ovl_29e8(&m);
}
static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    fn_ovl_8d10(&m);
}
static __inline__ void init_se(EgoSe *obj, EgoNode *parent, EgoStdMat *frame, EgoVec *pos, void *res, int idx) {
    struct { EgoSe *obj; EgoNode *parent; EgoStdMat *frame; EgoVec *pos; void *res; int idx; } m;
    m.obj = obj; m.parent = parent; m.frame = frame; m.pos = pos; m.res = res; m.idx = idx;
    fn_ovl_84a0(&m);
}
static __inline__ void play_se(EgoSe *obj, int delay) {
    struct { EgoSe *obj; int delay; } m;
    m.obj = obj; m.delay = delay;
    fn_ovl_8468(&m);
}
static __inline__ void init_bg(Ovl9132Light *obj, EgoNode *parent) {
    struct { Ovl9132Light *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_5e90(&m);
}
static __inline__ void fade_bg(Ovl9132Light *obj, int mode, float rate) {
    struct { Ovl9132Light *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void watera_start(Ovl9124Eff_09132_16f0 *eff)
{
    init_task(&eff->task, ego_multi_hit_strike_damage_fade_task_05s, eff);
    push_task(&g_ovl_dat_850, &eff->task.link);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    init_chr(&g_ovl_dat_920, &g_ovl_dat_868, g_ovl_b_4a0, 0);

    init_vec(&eff->pos, &g_ovl_dat_868);
    init_vec(&eff->scl, &g_ovl_dat_868);
    eff->scl.v.x = 1.0f;
    eff->scl.v.y = 1.0f;
    eff->scl.v.z = 1.0f;
    eff->scl.v.w = 1.1f;
    init_mat(&eff->mat, &g_ovl_dat_868, &g_ovl_dat_640, &eff->pos, &g_ovl_dat_610, &eff->scl);

    if (ego_chr_is_flying(g_ovl_b_4a0) != 0) {
        get_chr_pos(&g_ovl_dat_920, &eff->pos.v, 0);
        init_part(&eff->part, &g_ovl_dat_888, &eff->mat, g_ovl_ptr_b0dc, &g_ovl_dat_b0b0, 1);
    } else {
        get_chr_pos(&g_ovl_dat_920, &eff->pos.v, 1);
        eff->pos.v.y -= 0.2f;
        init_part(&eff->part, &g_ovl_dat_888, &eff->mat, g_ovl_ptr_b0dc, &g_ovl_dat_b0b0, 0);
    }

    init_se(&g_ovl_dat_8a8, &g_ovl_dat_868, &eff->mat, &g_ovl_dat_5b0, g_ovl_ptr_488, 0);
    play_se(&g_ovl_dat_8a8, 0);

    init_bg(&g_ovl_dat_d50, &g_ovl_dat_888);

    g_ovl_dat_d50.f6C = 0.5f;
    g_ovl_dat_d50.f68 = 0.5f;
    g_ovl_dat_d50.f64 = 0.5f;
    g_ovl_dat_d50.f60 = 0.5f;
    g_ovl_dat_d50.f38 = 0.5f;
    g_ovl_dat_d50.f34 = 0.5f;
    g_ovl_dat_d50.f30 = 0.5f;
    fade_bg(&g_ovl_dat_d50, 0, 0.1f);
}
