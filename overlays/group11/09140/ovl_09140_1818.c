#include "p6_overlay.h"

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec pos;         /* 0x120 */
    EgoVec scl;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    int unk2d0;         /* 0x2D0 */
    short unk2d4;       /* 0x2D4 */
} Arg09140;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3c[0x24];
    float f60;
    float f64;
    float f68;
    float f6c;
} Obj09140;

typedef struct Ovl9140Chr Ovl9140Chr;

extern void ego_multi_hit_strike_damage_fade_task_095s(void *);
extern EgoTaskTag D_01B00940;
extern EgoNode D_01B00958;
extern EgoNode D_01B00978;
extern EgoIVec D_01B009E0;
extern EgoStdMat D_01B00730;
extern EgoVec D_01B006A0;
extern EgoSe D_01B00BC0[2];
extern Ovl9140Chr D_01B00C30;
extern Obj09140 D_01B00CD0;
extern u8 D_01B00590;
extern void *D_01B00578;
extern struct HeapMgr D_01B0D930;
extern EgoPartRes *D_01B0D95C;

extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void fn_ovl_3268(void *);
extern void fn_ovl_6cc0(void *);
extern void fn_ovl_9430(void *);
extern int ego_chr_is_flying(int);
extern void fn_ovl_2fc8(void *);
extern void fn_ovl_b590(void *);
extern void fn_ovl_ad20(void *);
extern void fn_ovl_ace8(void *);
extern void fn_ovl_6008(void *);
extern void EgoBgVal_start_fade(void *);

static __inline__ void init_task(EgoTask *obj, void (*cb)(void *), Arg09140 *ctx) {
    struct { EgoTask *obj; void (*cb)(void *); Arg09140 *ctx; } m;
    m.obj = obj; m.cb = cb; m.ctx = ctx;
    EgoTask_init(&m);
}
static __inline__ void push_task(EgoTaskTag *tag, EgoListItm *link) {
    EgoTaskArg m;
    m.task = tag; m.link = link;
    EgoTaskTag_push_back(&m);
}
static __inline__ void init_chr(Ovl9140Chr *obj, EgoNode *parent, int id, u8 flags) {
    struct { Ovl9140Chr *obj; EgoNode *parent; int id; u8 flags; } m;
    m.obj = obj; m.parent = parent; m.id = id; m.flags = flags;
    fn_ovl_3268(&m);
}
static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_6cc0(&m);
}
static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    fn_ovl_9430(&m);
}
static __inline__ void get_chr_pos(Ovl9140Chr *obj, EgoFloat4 *out, int mode) {
    struct { Ovl9140Chr *obj; EgoFloat4 *out; int mode; } m;
    m.obj = obj; m.out = out; m.mode = mode;
    fn_ovl_2fc8(&m);
}
static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    fn_ovl_b590(&m);
}
static __inline__ void init_se(EgoSe *obj, EgoNode *parent, EgoStdMat *frame, EgoVec *pos, void *res, int idx) {
    struct { EgoSe *obj; EgoNode *parent; EgoStdMat *frame; EgoVec *pos; void *res; int idx; } m;
    m.obj = obj; m.parent = parent; m.frame = frame; m.pos = pos; m.res = res; m.idx = idx;
    fn_ovl_ad20(&m);
}
static __inline__ void play_se(EgoSe *obj, int delay) {
    struct { EgoSe *obj; int delay; } m;
    m.obj = obj; m.delay = delay;
    fn_ovl_ace8(&m);
}
static __inline__ void init_bg(Obj09140 *obj, EgoNode *parent) {
    struct { Obj09140 *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_6008(&m);
}
static __inline__ void fade_bg(Obj09140 *obj, int mode, float rate) {
    struct { Obj09140 *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void waterga_start(Arg09140 *arg0)
{
    init_task(&arg0->task, ego_multi_hit_strike_damage_fade_task_095s, arg0);
    push_task(&D_01B00940, &arg0->task.link);

    arg0->unk2d0 = 0;
    arg0->unk2d4 = 0;

    init_chr(&D_01B00C30, &D_01B00958, D_01B00590, 0);

    init_vec(&arg0->pos, &D_01B00958);
    init_vec(&arg0->scl, &D_01B00958);
    arg0->scl.v.x = 1.0f;
    arg0->scl.v.y = 1.0f;
    arg0->scl.v.z = 1.0f;
    arg0->scl.v.w = 1.0f;
    init_mat(&arg0->mat, &D_01B00958, &D_01B00730, &arg0->pos, &D_01B009E0, &arg0->scl);

    if (ego_chr_is_flying(D_01B00590) != 0) {
        get_chr_pos(&D_01B00C30, &arg0->pos.v, 0);
        init_part(&arg0->part, &D_01B00978, &arg0->mat, D_01B0D95C, &D_01B0D930, 1);
    } else {
        get_chr_pos(&D_01B00C30, &arg0->pos.v, 1);
        arg0->pos.v.y -= 0.2f;
        init_part(&arg0->part, &D_01B00978, &arg0->mat, D_01B0D95C, &D_01B0D930, 0);
    }

    init_se(&D_01B00BC0[0], &D_01B00958, &arg0->mat, &D_01B006A0, D_01B00578, 0);
    play_se(&D_01B00BC0[0], 0);

    init_se(&D_01B00BC0[1], &D_01B00958, &arg0->mat, &D_01B006A0, D_01B00578, 1);
    play_se(&D_01B00BC0[1], 0);

    init_bg(&D_01B00CD0, &D_01B00978);

    D_01B00CD0.f6c = 1.0f / 3.0f;
    D_01B00CD0.f68 = 1.0f / 3.0f;
    D_01B00CD0.f64 = 1.0f / 3.0f;
    D_01B00CD0.f60 = 1.0f / 3.0f;
    D_01B00CD0.f38 = 1.0f / 3.0f;
    D_01B00CD0.f34 = 1.0f / 3.0f;
    D_01B00CD0.f30 = 1.0f / 3.0f;

    fade_bg(&D_01B00CD0, 0, 0.1f);
}
