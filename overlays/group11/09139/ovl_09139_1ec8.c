#include "p6_overlay.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} ObjF30;

typedef struct Ovl9139Chr Ovl9139Chr;

typedef struct {
    EgoTask task;       /* 0x000 */
    u8 pad18[8];
    EgoNdPart part20;   /* 0x020 */
    EgoNdPart part120;  /* 0x120 */
    EgoNdPart part220;  /* 0x220 */
    EgoVec pos320;      /* 0x320 */
    EgoVec pos350;      /* 0x350 */
    EgoVec pos380;      /* 0x380 */
    EgoVec scl3B0;      /* 0x3B0 */
    EgoVec scl3E0;      /* 0x3E0 */
    EgoVec scl410;      /* 0x410 */
    EgoStdMat mat440;   /* 0x440 */
    EgoStdMat mat590;   /* 0x590 */
    EgoStdMat mat6E0;   /* 0x6E0 */
    float f830;         /* 0x830 */
    u16 state;          /* 0x834 */
} Work9139;

typedef struct {
    EgoListItm *w00;
    Work9139 *work;
} Task9139;

extern void *D_01B007D0;
extern s32 D_01B007D8;
extern u8 D_01B007E8;
extern EgoVec D_01B00900;
extern EgoStdMat D_01B00990;
extern EgoTaskTag D_01B00BA0;
extern EgoNode D_01B00BB8;
extern EgoNode D_01B00BD8;
extern EgoIVec D_01B00C40;
extern EgoSe D_01B00E20[2];
extern Ovl9139Chr D_01B00E90;
extern ObjF30 D_01B00F30;
extern struct HeapMgr D_01B0E2C0;
extern EgoPartRes *D_01B0E2EC;

extern void func_01B03960(void *);
extern void func_01B03C00(void *);
extern void func_01B069A0(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void func_01B07658(void *);
extern void func_01B09DC8(void *);
extern void func_01B0B680(void *);
extern void func_01B0B6B8(void *);
extern void func_01B0BF28(void *);
extern void EgoTask_init(void *);
extern void EgoListItm_unlink(void *);
extern void EgoTaskTag_push_back(void *);

static __inline__ void init_task(EgoTask *obj, void (*cb)(Task9139 *), Work9139 *ctx) {
    struct { EgoTask *obj; void (*cb)(Task9139 *); Work9139 *ctx; } m;
    m.obj = obj; m.cb = cb; m.ctx = ctx;
    EgoTask_init(&m);
}
static __inline__ void push_task(EgoTaskTag *tag, EgoListItm *link) {
    EgoTaskArg m;
    m.task = tag; m.link = link;
    EgoTaskTag_push_back(&m);
}
static __inline__ void init_chr(Ovl9139Chr *obj, EgoNode *parent, u32 id, u8 flags) {
    struct { Ovl9139Chr *obj; EgoNode *parent; u32 id; u8 flags; } m;
    m.obj = obj; m.parent = parent; m.id = id; m.flags = flags;
    func_01B03C00(&m);
}
static __inline__ void get_chr_pos(Ovl9139Chr *obj, EgoFloat4 *out, int mode) {
    struct { Ovl9139Chr *obj; EgoFloat4 *out; int mode; } m;
    m.obj = obj; m.out = out; m.mode = mode;
    func_01B03960(&m);
}
static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B07658(&m);
}
static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    func_01B09DC8(&m);
}
static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    func_01B0BF28(&m);
}
static __inline__ void init_se(EgoSe *obj, EgoNode *parent, EgoStdMat *frame, EgoVec *pos, void *res, int idx) {
    struct { EgoSe *obj; EgoNode *parent; EgoStdMat *frame; EgoVec *pos; void *res; int idx; } m;
    m.obj = obj; m.parent = parent; m.frame = frame; m.pos = pos; m.res = res; m.idx = idx;
    func_01B0B6B8(&m);
}
static __inline__ void play_se(EgoSe *obj, int delay) {
    struct { EgoSe *obj; int delay; } m;
    m.obj = obj; m.delay = delay;
    func_01B0B680(&m);
}
static __inline__ void init_bg(ObjF30 *obj, EgoNode *parent) {
    struct { ObjF30 *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B069A0(&m);
}
static __inline__ void fade_bg(ObjF30 *obj, int mode, float rate) {
    struct { ObjF30 *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}
static __inline__ void fade_bg_thresh(ObjF30 *obj, int mode, float rate, float thresh) {
    struct { ObjF30 *obj; int mode; float rate; float thresh; } m;
    m.obj = obj; m.mode = mode; m.rate = rate; m.thresh = thresh;
    EgoBgVal_start_fade_with_threshold(&m);
}
static __inline__ void unlink_item(EgoListItm *item) {
    EgoListItm *m = item;
    EgoListItm_unlink(&m);
}

void thundaga_uw_task(Task9139 *a0)
{
    Work9139 *w = a0->work;
    float t;

    t = w->f830 + (1.0f / 30.0f);
    w->f830 = t;
    switch (w->state) {
    case 0:
        if (t >= 1.35f) {
            init_vec(&w->pos350, &D_01B00BB8);
            get_chr_pos(&D_01B00E90, &w->pos350.v, 0);
            w->pos350.v.y += 10.0f;

            init_vec(&w->scl3E0, &D_01B00BB8);
            w->scl3E0.v.x = 1.0f;
            w->scl3E0.v.y = 1.0f;
            w->scl3E0.v.z = 1.0f;
            w->scl3E0.v.w = 0.8f;
            init_mat(&w->mat590, &D_01B00BB8, &D_01B00990, &w->pos350, &D_01B00C40, &w->scl3E0);

            init_part(&w->part120, &D_01B00BD8, &w->mat590, D_01B0E2EC, &D_01B0E2C0, 0);

            MsSetDamage(D_01B007D8, -5, 0);
            w->state = 1;
        }
        break;
    case 1:
        if (t >= 1.9f) {
            init_vec(&w->pos320, &D_01B00BB8);
            get_chr_pos(&D_01B00E90, &w->pos320.v, 0);
            w->pos320.v.y -= 50.0f;

            init_vec(&w->scl410, &D_01B00BB8);
            w->scl410.v.x = 1.0f;
            w->scl410.v.y = 1.0f;
            w->scl410.v.z = 1.0f;
            w->scl410.v.w = 0.8f;
            init_mat(&w->mat6E0, &D_01B00BB8, &D_01B00990, &w->pos320, &D_01B00C40, &w->scl410);

            init_part(&w->part220, &D_01B00BD8, &w->mat6E0, D_01B0E2EC, &D_01B0E2C0, 2);

            w->state++;
        }
        break;
    case 2:
        if (t >= 2.0f) {
            D_01B00F30.f6C = 1.0f;
            D_01B00F30.f68 = 1.0f;
            D_01B00F30.f64 = 1.0f;
            D_01B00F30.f60 = 1.0f;
            D_01B00F30.f38 = 1.0f;
            D_01B00F30.f34 = 1.0f;
            D_01B00F30.f30 = 1.0f;

            fade_bg_thresh(&D_01B00F30, 0, 0.05f, 1.0f);
            unlink_item(a0->w00);
        }
        break;
    }
}

void thundaga_uw_start(Work9139 *w)
{
    init_task(&w->task, thundaga_uw_task, w);
    push_task(&D_01B00BA0, &w->task.link);

    w->f830 = 0.0f;
    w->state = 0;

    init_chr(&D_01B00E90, &D_01B00BB8, D_01B007E8, 0);

    init_vec(&w->pos380, &D_01B00BB8);
    get_chr_pos(&D_01B00E90, &w->pos380.v, 0);

    init_vec(&w->scl3B0, &D_01B00BB8);
    w->scl3B0.v.x = 1.0f;
    w->scl3B0.v.y = 1.0f;
    w->scl3B0.v.z = 1.0f;
    w->scl3B0.v.w = 0.8f;
    init_mat(&w->mat440, &D_01B00BB8, &D_01B00990, &w->pos380, &D_01B00C40, &w->scl3B0);

    init_part(&w->part20, &D_01B00BD8, &w->mat440, D_01B0E2EC, &D_01B0E2C0, 1);

    init_se(&D_01B00E20[0], &D_01B00BB8, &w->mat440, &D_01B00900, D_01B007D0, 0);
    play_se(&D_01B00E20[0], 0);

    init_se(&D_01B00E20[1], &D_01B00BB8, &w->mat440, &D_01B00900, D_01B007D0, 1);
    play_se(&D_01B00E20[1], 0);

    init_bg(&D_01B00F30, &D_01B00BD8);

    D_01B00F30.f6C = 1.0f / 3.0f;
    D_01B00F30.f68 = 1.0f / 3.0f;
    D_01B00F30.f64 = 1.0f / 3.0f;
    D_01B00F30.f60 = 1.0f / 3.0f;
    D_01B00F30.f38 = 1.0f / 3.0f;
    D_01B00F30.f34 = 1.0f / 3.0f;
    D_01B00F30.f30 = 1.0f / 3.0f;

    fade_bg(&D_01B00F30, 0, 0.1f);
}
