#include "p6_overlay.h"
#include "externs.h"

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
} ObjC30_09126_1c38;

typedef struct {
    EgoTask task;       /* 0x000 */
    u8 pad18[8];
    EgoNdPart part20;   /* 0x020 */
    EgoNdPart part120;  /* 0x120 */
    EgoVec pos220;      /* 0x220 */
    EgoVec pos250;      /* 0x250 */
    EgoVec scl280;      /* 0x280 */
    EgoVec scl2B0;      /* 0x2B0 */
    EgoStdMat mat2E0;   /* 0x2E0 */
    EgoStdMat mat430;   /* 0x430 */
    float f580;         /* 0x580 */
    u16 state;          /* 0x584 */
} Work9126_09126_1c38;

typedef struct Ovl9126Chr Ovl9126Chr;

extern s32 D_01B004D8;
extern u8 D_01B004F0;
extern EgoVec D_01B00600;
extern EgoTaskTag D_01B008A0;
extern EgoStdMat D_01B009D0;
extern EgoSe D_01B00B20[2];
extern ObjC30_09126_1c38 D_01B00C30;

extern void fira_single_task(void);
extern void fira_multi_task(void);
extern int ego_chr_is_flying(u32);
extern void func_01B03730(void *);
extern void func_01B064D0(void *);
extern void EgoBgVal_start_fade(void *);
extern void func_01B0B1B0(void *);
extern void func_01B0B1E8(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

static __inline__ void init_chr(Ovl9126Chr *obj, EgoNode *parent, u32 id, u8 flags) {
    struct { Ovl9126Chr *obj; EgoNode *parent; u32 id; u8 flags; } m;
    m.obj = obj; m.parent = parent; m.id = id; m.flags = flags;
    func_01B03730(&m);
}
static __inline__ void init_task(EgoTask *obj, void (*cb)(void), Work9126_09126_1c38 *ctx) {
    struct { EgoTask *obj; void (*cb)(void); Work9126_09126_1c38 *ctx; } m;
    m.obj = obj; m.cb = cb; m.ctx = ctx;
    EgoTask_init(&m);
}
static __inline__ void push_task(EgoTaskTag *tag, EgoListItm *link) {
    EgoTaskArg m;
    m.task = tag; m.link = link;
    EgoTaskTag_push_back(&m);
}
static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B07188(&m);
}
static __inline__ void get_chr_pos(Ovl9126Chr *obj, EgoFloat4 *out, int mode) {
    struct { Ovl9126Chr *obj; EgoFloat4 *out; int mode; } m;
    m.obj = obj; m.out = out; m.mode = mode;
    func_01B03490(&m);
}
static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    func_01B098F8(&m);
}
static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, s32 res, struct HeapMgr *heap, int idx) {
    struct { EgoNdPart *obj; EgoNode *parent; EgoStdMat *transform; s32 res; struct HeapMgr *heap; int idx; } m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    func_01B0BA58(&m);
}
static __inline__ void init_se(EgoSe *obj, EgoNode *parent, EgoStdMat *frame, EgoVec *pos, s32 res, int idx) {
    struct { EgoSe *obj; EgoNode *parent; EgoStdMat *frame; EgoVec *pos; s32 res; int idx; } m;
    m.obj = obj; m.parent = parent; m.frame = frame; m.pos = pos; m.res = res; m.idx = idx;
    func_01B0B1E8(&m);
}
static __inline__ void play_se(EgoSe *obj, int delay) {
    struct { EgoSe *obj; int delay; } m;
    m.obj = obj; m.delay = delay;
    func_01B0B1B0(&m);
}
static __inline__ void init_bg(ObjC30_09126_1c38 *obj, EgoNode *parent) {
    struct { ObjC30_09126_1c38 *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B064D0(&m);
}
static __inline__ void fade_bg(ObjC30_09126_1c38 *obj, int mode, float rate) {
    struct { ObjC30_09126_1c38 *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void fira_start(Work9126_09126_1c38 *w)
{
    ObjC30_09126_1c38 *o = &D_01B00C30;

    init_chr((Ovl9126Chr *)D_01B00B90, (EgoNode *)D_01B008B8, D_01B004F0, 0);

    if (ego_chr_is_flying(D_01B004F0) != 0) {
        init_task(&w->task, fira_single_task, w);
        push_task(&D_01B008A0, &w->task.link);

        w->f580 = 0.0f;
        w->state = 0;

        init_vec(&w->pos220, (EgoNode *)D_01B008B8);
        get_chr_pos((Ovl9126Chr *)D_01B00B90, &w->pos220.v, 0);

        init_vec(&w->scl280, (EgoNode *)D_01B008B8);
        w->scl280.v.x = 1.0f;
        w->scl280.v.y = 1.0f;
        w->scl280.v.z = 1.0f;
        w->scl280.v.w = 1.0f;
        init_mat(&w->mat2E0, (EgoNode *)D_01B008B8, (EgoStdMat *)D_01B00690, &w->pos220, (EgoIVec *)D_01B00940, &w->scl280);

        init_part(&w->part20, (EgoNode *)D_01B008D8, &w->mat2E0, D_01B0DE1C, (struct HeapMgr *)D_01B0DDF0, 2);
    } else {
        init_task(&w->task, fira_multi_task, w);
        push_task(&D_01B008A0, &w->task.link);

        w->f580 = 0.0f;
        w->state = 0;

        init_vec(&w->pos220, (EgoNode *)D_01B008B8);
        get_chr_pos((Ovl9126Chr *)D_01B00B90, &w->pos220.v, 0);

        init_vec(&w->scl280, (EgoNode *)D_01B008B8);
        w->scl280.v.x = 1.0f;
        w->scl280.v.y = 1.0f;
        w->scl280.v.z = 1.0f;
        w->scl280.v.w = 1.0f;
        init_mat(&w->mat2E0, (EgoNode *)D_01B008B8, (EgoStdMat *)D_01B00690, &w->pos220, (EgoIVec *)D_01B00940, &w->scl280);

        init_part(&w->part20, (EgoNode *)D_01B008D8, &w->mat2E0, D_01B0DE1C, (struct HeapMgr *)D_01B0DDF0, 1);
    }

    init_se(&D_01B00B20[0], (EgoNode *)D_01B008B8, &D_01B009D0, &D_01B00600, D_01B004D8, 0);
    play_se(&D_01B00B20[0], 0);

    init_se(&D_01B00B20[1], (EgoNode *)D_01B008B8, &D_01B009D0, &D_01B00600, D_01B004D8, 1);
    play_se(&D_01B00B20[1], 0);

    init_bg(o, (EgoNode *)D_01B008D8);

    o->f6C = 0.5f;
    o->f68 = 0.5f;
    o->f64 = 0.5f;
    o->f60 = 0.5f;
    o->f38 = 0.5f;
    o->f34 = 0.5f;
    o->f30 = 0.5f;

    fade_bg(o, 0, 0.1f);
}
