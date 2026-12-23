#include "p6_overlay.h"

#include "ovl_resident.h"
#include "externs.h"
extern void seed_burst_volley_task(void *);
extern void func_01B0A5A0(void *);
extern void func_01B0A568(void *);

extern EgoSe D_01B00E18;
extern EgoVec D_01B00610;
extern float D_01B00A80[4][4];
extern u8 D_01B00B50[];
extern struct Oef2Hdr *D_01B004D8;
extern float D_01B00BD4;

typedef struct {
    EgoTask task;
    float unk18;
    float unk1C;
    s16 unk20;
    u8 pad22[0x80E];
    EgoVec pos;         /* 0x830 */
    EgoVec scl;         /* 0x860 */
    EgoStdMat mat;      /* 0x890 */
    EgoFloat4 unk9E0;   /* 0x9E0 */
} Sub4910;

static __inline__ void init_task(EgoTask *obj, void (*cb)(void *), Sub4910 *ctx) {
    struct { EgoTask *obj; void (*cb)(void *); Sub4910 *ctx; } m;
    m.obj = obj;
    m.cb = cb;
    m.ctx = ctx;
    EgoTask_init(&m);
}

static __inline__ void push_task(EgoTaskTag *tag, EgoListItm *link) {
    EgoTaskArg m;
    m.task = tag;
    m.link = link;
    EgoTaskTag_push_back(&m);
}

static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    func_01B05C60(&m);
}

static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *n0; EgoIVec *n1; EgoVec *n2; } m;
    m.obj = obj;
    m.ringParent = ringParent;
    m.parent = parent;
    m.n0 = pos;
    m.n1 = rot;
    m.n2 = scl;
    func_01B08CB0(&m);
}

static __inline__ void init_se(EgoSe *obj, EgoNode *parent, EgoStdMat *frame, EgoVec *pos, struct Oef2Hdr *res, int idx) {
    struct { EgoSe *obj; EgoNode *parent; EgoStdMat *frame; EgoVec *pos; struct Oef2Hdr *res; int idx; } m;
    m.obj = obj;
    m.parent = parent;
    m.frame = frame;
    m.pos = pos;
    m.res = res;
    m.idx = idx;
    func_01B0A5A0(&m);
}

static __inline__ void play_se(EgoSe *obj, int delay) {
    struct { EgoSe *obj; int delay; } m;
    m.obj = obj;
    m.delay = delay;
    func_01B0A568(&m);
}

void seed_burst_volley_start(Sub4910 *a0) {
    float vec[4];

    init_task(&a0->task, seed_burst_volley_task, a0);
    push_task((EgoTaskTag *)D_01B008B0, &a0->task.link);

    a0->unk20 = 0;
    a0->unk18 = 0.0f;
    a0->unk1C = 0.0f;

    init_vec(&a0->pos, (EgoNode *)D_01B008C8);
    vec[0] = 0.0f;
    vec[1] = -7.5f;
    vec[2] = -10.0f;
    vec[3] = 1.0f;
    sceVu0ApplyMatrix(&a0->pos.v, D_01B00A80, vec);

    init_vec(&a0->scl, (EgoNode *)D_01B008C8);
    a0->scl.v.x = 1.0f;
    a0->scl.v.y = 1.0f;
    a0->scl.v.z = 1.0f;
    a0->scl.v.w = 0.35999998f;
    init_mat(&a0->mat, (EgoNode *)D_01B008C8, (EgoStdMat *)D_01B006A0, &a0->pos, (EgoIVec *)D_01B00950, &a0->scl);

    init_se(&D_01B00E18, (EgoNode *)D_01B008C8, (EgoStdMat *)D_01B00C00, &D_01B00610, D_01B004D8, 0);
    play_se(&D_01B00E18, 0);

    sceVu0CopyVector(&a0->unk9E0, D_01B00B50);
    a0->unk9E0.y -= D_01B00BD4 * 10.0f;
}
