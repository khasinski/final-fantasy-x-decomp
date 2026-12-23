/* EE Battle-Effect Overlay: group 0x11, file 09127 (shared by 9127, 9130, 9131)
 * .text: 0x01B01770..0x01B019E4 (1 function, 628B).
 */
#include "p6_overlay.h"
#include "externs.h"

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec scl;         /* 0x120 */
    EgoVec pos;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    float f2D0;         /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9127Eff;

typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
    u8 pad3C[0x24];
    float f60, f64, f68, f6C;
} Ovl9127ObjC30;

typedef struct Ovl9127Chr Ovl9127Chr;

extern EgoVec D_01B00600;
extern EgoNode D_01B008B8;
extern EgoIVec D_01B00940;
extern EgoSe D_01B00B20[2];
extern Ovl9127Chr D_01B00B90;
extern Ovl9127ObjC30 D_01B00C30;
extern struct HeapMgr D_01B0D800;
extern EgoPartRes *D_01B0D82C;

extern void fira_uw_task(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void func_01B03138(void *);
extern void func_01B06B90(void *);
extern void func_01B02E98(void *);
extern void func_01B09300(void *);
extern void func_01B0B460(void *);
extern void func_01B0ABF0(void *);
extern void func_01B0ABB8(void *);
extern void func_01B05ED8(void *);
extern void EgoBgVal_start_fade(void *);

static __inline__ void init_task(EgoTask *obj, void (*cb)(void *), Ovl9127Eff *ctx) {
    struct { EgoTask *obj; void (*cb)(void *); Ovl9127Eff *ctx; } m;
    m.obj = obj; m.cb = cb; m.ctx = ctx;
    EgoTask_init(&m);
}
static __inline__ void push_task(EgoTaskTag *tag, EgoListItm *link) {
    EgoTaskArg m;
    m.task = tag; m.link = link;
    EgoTaskTag_push_back(&m);
}
static __inline__ void init_chr(Ovl9127Chr *obj, EgoNode *parent, u32 id, u8 flags) {
    struct { Ovl9127Chr *obj; EgoNode *parent; u32 id; u8 flags; } m;
    m.obj = obj; m.parent = parent; m.id = id; m.flags = flags;
    func_01B03138(&m);
}
static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B06B90(&m);
}
static __inline__ void get_chr_pos(Ovl9127Chr *obj, EgoFloat4 *out, int mode) {
    struct { Ovl9127Chr *obj; EgoFloat4 *out; int mode; } m;
    m.obj = obj; m.out = out; m.mode = mode;
    func_01B02E98(&m);
}
static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    func_01B09300(&m);
}
static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    func_01B0B460(&m);
}
static __inline__ void init_se(EgoSe *obj, EgoNode *parent, EgoStdMat *frame, EgoVec *pos, void *res, int idx) {
    struct { EgoSe *obj; EgoNode *parent; EgoStdMat *frame; EgoVec *pos; void *res; int idx; } m;
    m.obj = obj; m.parent = parent; m.frame = frame; m.pos = pos; m.res = res; m.idx = idx;
    func_01B0ABF0(&m);
}
static __inline__ void play_se(EgoSe *obj, int delay) {
    struct { EgoSe *obj; int delay; } m;
    m.obj = obj; m.delay = delay;
    func_01B0ABB8(&m);
}
static __inline__ void init_bg(Ovl9127ObjC30 *obj, EgoNode *parent) {
    struct { Ovl9127ObjC30 *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B05ED8(&m);
}
static __inline__ void fade_bg(Ovl9127ObjC30 *obj, int mode, float rate) {
    struct { Ovl9127ObjC30 *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void fira_uw_start(Ovl9127Eff *eff)
{
    init_task(&eff->task, fira_uw_task, eff);
    push_task((EgoTaskTag *)D_01B008A0, &eff->task.link);

    eff->f2D0 = 0.0f;
    eff->h2D4 = 0;

    init_chr(&D_01B00B90, &D_01B008B8, D_01B004F0, 0);

    init_vec(&eff->pos, &D_01B008B8);
    get_chr_pos(&D_01B00B90, &eff->pos.v, 0);

    init_vec(&eff->scl, &D_01B008B8);
    eff->scl.v.x = 1.0f;
    eff->scl.v.y = 1.0f;
    eff->scl.v.z = 1.0f;
    eff->scl.v.w = 1.0f;
    init_mat(&eff->mat, &D_01B008B8, (EgoStdMat *)D_01B00690, &eff->pos, &D_01B00940, &eff->scl);

    init_part(&eff->part, (EgoNode *)D_01B008D8, &eff->mat, D_01B0D82C, &D_01B0D800, 3);

    init_se(&D_01B00B20[0], &D_01B008B8, (EgoStdMat *)D_01B009D0, &D_01B00600, D_01B004D8, 0);
    play_se(&D_01B00B20[0], 0);

    init_se(&D_01B00B20[1], &D_01B008B8, (EgoStdMat *)D_01B009D0, &D_01B00600, D_01B004D8, 1);
    play_se(&D_01B00B20[1], 0);

    init_bg(&D_01B00C30, (EgoNode *)D_01B008D8);

    D_01B00C30.f60 = D_01B00C30.f64 = D_01B00C30.f68 = D_01B00C30.f6C = 0.5f;
    D_01B00C30.f34 = D_01B00C30.f38 = 0.5f;
    D_01B00C30.f30 = 0.5f;
    fade_bg(&D_01B00C30, 0, 0.1f);
}
