#include "p6_overlay.h"
#include "externs.h"

extern void firaga_uw_task(void);
extern void EgoTask_init(void *msg);
extern void EgoTaskTag_push_back(void *msg);
extern void fn_ovl_3140(void *msg);
extern void fn_ovl_6b98(void *msg);
extern void fn_ovl_2ea0(void *msg);
extern void fn_ovl_9308(void *msg);
extern void fn_ovl_b468(void *msg);
extern void fn_ovl_abf8(void *msg);
extern void fn_ovl_abc0(void *msg);
extern void fn_ovl_5ee0(void *msg);
extern void EgoBgVal_start_fade(void *msg);

typedef struct Ovl9135Chr Ovl9135Chr;
typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
    u8 pad3C[0x24];
    float f60, f64, f68, f6C;
} Ovl9135Light;

extern Ovl9135Chr g_ovl_dat_0b90;
extern EgoNode g_ovl_dat_08b8;
extern EgoIVec g_ovl_dat_0940;
extern EgoPartRes *g_ovl_res;
extern struct HeapMgr g_ovl_mgr;
extern EgoSe g_ovl_dat_0b20[2];
extern Ovl9135Light g_ovl_light;

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec pos;         /* 0x120 */
    EgoVec scl;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    int w2D0;           /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9135Eff;

static __inline__ void init_task(EgoTask *obj, void (*cb)(void), Ovl9135Eff *ctx) {
    struct { EgoTask *obj; void (*cb)(void); Ovl9135Eff *ctx; } m;
    m.obj = obj; m.cb = cb; m.ctx = ctx;
    EgoTask_init(&m);
}
static __inline__ void push_task(EgoTaskTag *tag, EgoListItm *link) {
    EgoTaskArg m;
    m.task = tag; m.link = link;
    EgoTaskTag_push_back(&m);
}
static __inline__ void init_chr(Ovl9135Chr *obj, EgoNode *parent, int id, u8 flags) {
    struct { Ovl9135Chr *obj; EgoNode *parent; int id; u8 flags; } m;
    m.obj = obj; m.parent = parent; m.id = id; m.flags = flags;
    fn_ovl_3140(&m);
}
static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_6b98(&m);
}
static __inline__ void get_chr_pos(Ovl9135Chr *obj, EgoFloat4 *out, int mode) {
    struct { Ovl9135Chr *obj; EgoFloat4 *out; int mode; } m;
    m.obj = obj; m.out = out; m.mode = mode;
    fn_ovl_2ea0(&m);
}
static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    fn_ovl_9308(&m);
}
static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    fn_ovl_b468(&m);
}
static __inline__ void init_se(EgoSe *obj, EgoNode *parent, EgoStdMat *frame, EgoVec *pos, void *res, int idx) {
    struct { EgoSe *obj; EgoNode *parent; EgoStdMat *frame; EgoVec *pos; void *res; int idx; } m;
    m.obj = obj; m.parent = parent; m.frame = frame; m.pos = pos; m.res = res; m.idx = idx;
    fn_ovl_abf8(&m);
}
static __inline__ void play_se(EgoSe *obj, int delay) {
    struct { EgoSe *obj; int delay; } m;
    m.obj = obj; m.delay = delay;
    fn_ovl_abc0(&m);
}
static __inline__ void init_bg(Ovl9135Light *obj, EgoNode *parent) {
    struct { Ovl9135Light *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_5ee0(&m);
}
static __inline__ void fade_bg(Ovl9135Light *obj, int mode, float rate) {
    struct { Ovl9135Light *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void firaga_uw_start(Ovl9135Eff *eff) {
    init_task(&eff->task, firaga_uw_task, eff);
    push_task((EgoTaskTag *)g_ovl_dat_08a0, &eff->task.link);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    init_chr(&g_ovl_dat_0b90, &g_ovl_dat_08b8, g_ovl_b4f0, 0);

    init_vec(&eff->pos, &g_ovl_dat_08b8);
    get_chr_pos(&g_ovl_dat_0b90, &eff->pos.v, 0);

    init_vec(&eff->scl, &g_ovl_dat_08b8);
    eff->scl.v.x = 1.0f;
    eff->scl.v.y = 1.0f;
    eff->scl.v.z = 1.0f;
    eff->scl.v.w = 0.9f;
    init_mat(&eff->mat, &g_ovl_dat_08b8, (EgoStdMat *)g_ovl_dat_0690, &eff->pos, &g_ovl_dat_0940, &eff->scl);

    init_part(&eff->part, (EgoNode *)g_ovl_dat_08d8, &eff->mat, g_ovl_res, &g_ovl_mgr, 0);

    init_se(&g_ovl_dat_0b20[0], &g_ovl_dat_08b8, &eff->mat, &eff->pos, g_ovl_p4d8, 0);
    play_se(&g_ovl_dat_0b20[0], 0);

    init_se(&g_ovl_dat_0b20[1], &g_ovl_dat_08b8, &eff->mat, &eff->pos, g_ovl_p4d8, 1);
    play_se(&g_ovl_dat_0b20[1], 0);

    init_bg(&g_ovl_light, (EgoNode *)g_ovl_dat_08d8);

    g_ovl_light.f30 = g_ovl_light.f60 = 0.5f;
    g_ovl_light.f38 = g_ovl_light.f64 = g_ovl_light.f68 = g_ovl_light.f6C = 1.0f / 3.0f;
    g_ovl_light.f34 = 1.0f / 3.0f;
    fade_bg(&g_ovl_light, 0, 0.1f);
}
