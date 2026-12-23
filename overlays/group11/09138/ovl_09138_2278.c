/* 09138 effect init (828 B). */

#include "p6_overlay.h"
#include "externs.h"

typedef struct {
    EgoTask task;       /* 0x000 */
    u8 pad18[8];
    EgoNdPart part20;   /* 0x020 */
    u8 pad120[0x260];
    EgoVec pos380;      /* 0x380 */
    EgoVec scl3B0;      /* 0x3B0 */
    u8 pad3E0[0x60];
    EgoStdMat mat440;   /* 0x440 */
    u8 pad590[0x2A0];
    s32 w830;           /* 0x830 */
    float f834;         /* 0x834 */
    s16 h838;           /* 0x838 */
} Work9138_09138_2278;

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
} ObjF80_09138_2278;

typedef struct Ovl9138Chr Ovl9138Chr;

extern void *D_01B00820;
extern EgoVec D_01B00950;
extern EgoTaskTag D_01B00BF0;
extern EgoSe D_01B00E70[2];
extern Ovl9138Chr D_01B00EE0;
extern ObjF80_09138_2278 D_01B00F80;
extern EgoPartRes *D_01B0E3FC;

extern void thundaga_task(void);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void func_01B03D08(void *);
extern void func_01B0B7C0(void *);
extern void func_01B0B788(void *);
extern s32 ego_chr_is_flying(u32);
extern void func_01B03A68(void *);
extern void func_01B06AA8(void *);
extern void EgoBgVal_start_fade(void *);

static __inline__ void init_task(EgoTask *obj, void (*cb)(void), Work9138_09138_2278 *ctx) {
    struct { EgoTask *obj; void (*cb)(void); Work9138_09138_2278 *ctx; } m;
    m.obj = obj; m.cb = cb; m.ctx = ctx;
    EgoTask_init(&m);
}
static __inline__ void push_task(EgoTaskTag *tag, EgoListItm *link) {
    EgoTaskArg m;
    m.task = tag; m.link = link;
    EgoTaskTag_push_back(&m);
}
static __inline__ void init_chr(Ovl9138Chr *obj, EgoNode *parent, u32 id, u8 flags) {
    struct { Ovl9138Chr *obj; EgoNode *parent; u32 id; u8 flags; } m;
    m.obj = obj; m.parent = parent; m.id = id; m.flags = flags;
    func_01B03D08(&m);
}
static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B07760(&m);
}
static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    func_01B09ED0(&m);
}
static __inline__ void init_se(EgoSe *obj, EgoNode *parent, EgoStdMat *frame, EgoVec *pos, void *res, int idx) {
    struct { EgoSe *obj; EgoNode *parent; EgoStdMat *frame; EgoVec *pos; void *res; int idx; } m;
    m.obj = obj; m.parent = parent; m.frame = frame; m.pos = pos; m.res = res; m.idx = idx;
    func_01B0B7C0(&m);
}
static __inline__ void play_se(EgoSe *obj, int delay) {
    struct { EgoSe *obj; int delay; } m;
    m.obj = obj; m.delay = delay;
    func_01B0B788(&m);
}
static __inline__ void get_chr_pos(Ovl9138Chr *obj, EgoFloat4 *out, int mode) {
    struct { Ovl9138Chr *obj; EgoFloat4 *out; int mode; } m;
    m.obj = obj; m.out = out; m.mode = mode;
    func_01B03A68(&m);
}
static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    func_01B0C030(&m);
}
static __inline__ void init_bg(ObjF80_09138_2278 *obj, EgoNode *parent) {
    struct { ObjF80_09138_2278 *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B06AA8(&m);
}
static __inline__ void fade_bg(ObjF80_09138_2278 *obj, int mode, float rate) {
    struct { ObjF80_09138_2278 *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void thundaga_start(Work9138_09138_2278 *w)
{
    init_task(&w->task, thundaga_task, w);
    push_task(&D_01B00BF0, &w->task.link);

    w->w830 = 0;
    w->h838 = 0;

    init_chr(&D_01B00EE0, (EgoNode *)D_01B00C08, D_01B00838, 0);

    init_vec(&w->pos380, (EgoNode *)D_01B00C08);
    init_vec(&w->scl3B0, (EgoNode *)D_01B00C08);

    w->scl3B0.v.x = 1.0f;
    w->scl3B0.v.y = 1.0f;
    w->scl3B0.v.z = 1.0f;
    init_mat(&w->mat440, (EgoNode *)D_01B00C08, (EgoStdMat *)D_01B009E0, &w->pos380, (EgoIVec *)D_01B00C90, &w->scl3B0);

    init_se(&D_01B00E70[0], (EgoNode *)D_01B00C08, &w->mat440, &D_01B00950, D_01B00820, 0);
    play_se(&D_01B00E70[0], 0);

    init_se(&D_01B00E70[1], (EgoNode *)D_01B00C08, &w->mat440, &D_01B00950, D_01B00820, 1);
    play_se(&D_01B00E70[1], 0);

    if (ego_chr_is_flying(D_01B00838) != 0) {
        get_chr_pos(&D_01B00EE0, &w->pos380.v, 0);
        w->scl3B0.v.w = 0.96000004f;
        w->f834 = 1.3f;
        init_part(&w->part20, (EgoNode *)D_01B00C28, &w->mat440, D_01B0E3FC, (struct HeapMgr *)D_01B0E3D0, 3);
    } else {
        get_chr_pos(&D_01B00EE0, &w->pos380.v, 1);
        w->pos380.v.y -= 0.2f;
        w->f834 = 1.0f;
        w->scl3B0.v.w = 0.24000001f;
        init_part(&w->part20, (EgoNode *)D_01B00C28, &w->mat440, D_01B0E3FC, (struct HeapMgr *)D_01B0E3D0, 0);
    }

    init_bg(&D_01B00F80, (EgoNode *)D_01B00C28);

    D_01B00F80.f6C = 1.0f / 3.0f;
    D_01B00F80.f68 = 1.0f / 3.0f;
    D_01B00F80.f64 = 1.0f / 3.0f;
    D_01B00F80.f60 = 1.0f / 3.0f;
    D_01B00F80.f38 = 1.0f / 3.0f;
    D_01B00F80.f34 = 1.0f / 3.0f;
    D_01B00F80.f30 = 1.0f / 3.0f;
    fade_bg(&D_01B00F80, 0, 0.1f);
}
