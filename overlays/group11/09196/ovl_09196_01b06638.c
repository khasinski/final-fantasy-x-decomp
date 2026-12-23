#include "common.h"
#include "p6_overlay.h"

typedef struct {
    EgoTask task;           /* 0x000 */
    u8 pad18[4];
    s32 f1C;                /* 0x01C */
    s32 f20;                /* 0x020 */
    void *f24;              /* 0x024 */
    void *f28;              /* 0x028 */
    void *f2C;              /* 0x02C */
    u8 f30[0x30];           /* 0x030 */
    float f60;              /* 0x060 */
    float f64;              /* 0x064 */
    float f68;              /* 0x068 */
    u8 pad6C[0x14];
    u8 f80[0x30];           /* 0x080 */
    s32 fB0;                /* 0x0B0 */
    s32 fB4;                /* 0x0B4 */
    s32 fB8;                /* 0x0B8 */
    u8 padBC[0x14];
    EgoVec fD0;             /* 0x0D0 */
    EgoVec f100;            /* 0x100 */
    EgoIVec f130;           /* 0x130 */
    EgoStdMat f160;         /* 0x160 */
} Obj6638;

extern EgoNode g_sym_0b18;
extern EgoNode g_sym_0b50;

extern void anima_summon_viewport_task(void);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void fn_01b11270(void *);
extern void fn_01b13678(void *);
extern void fn_01b14ac8(void *);
extern void fn_01b12fe0(void *);

extern s32 MsCameraGet(s32, s32, s32);
extern void MsSetScreenInfo(s32, s32, s32);
extern void MsSetScreenData(s32, s32, s32, s32, s32, s32, s32);
extern void MsSetDrawData(s32, s32, s32, s32, s32);
extern void Sg_AccSetAlpha(s32, s32);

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

static __inline__ void call_EgoVec_init(EgoVec *obj, EgoNode *parent) {
    struct {
        EgoVec *obj;
        EgoNode *parent;
    } m;
    m.obj = obj;
    m.parent = parent;
    fn_01b11270(&m);
}

static __inline__ void call_EgoIVec_init(EgoIVec *obj, EgoNode *parent) {
    struct {
        EgoIVec *obj;
        EgoNode *parent;
    } m;
    m.obj = obj;
    m.parent = parent;
    fn_01b13678(&m);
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
    fn_01b14ac8(&m);
}

static __inline__ void call_fn_01b12fe0(void *obj, EgoNode *ring, EgoStdMat *parent) {
    struct {
        void *obj;
        EgoNode *ring;
        EgoStdMat *parent;
    } m;
    m.obj = obj;
    m.ring = ring;
    m.parent = parent;
    fn_01b12fe0(&m);
}

void anima_summon_viewport_start(Obj6638 *s0, EgoStdMat *a1) {
    call_EgoTask_init(&s0->task, anima_summon_viewport_task, s0);
    call_EgoTaskTag_push_back(&g_sym_0b18, &s0->task);

    s0->f20 = MsCameraGet(1, 1, 7);
    MsSetScreenInfo(0, 1, 0);
    MsSetScreenInfo(1, 1, 1);
    MsSetScreenData(0, 0, 0, 0x200, 0x1A0, 0, -1);
    MsSetDrawData(0, 0, 0, 0x200, 0x1A0);
    MsSetScreenData(1, 0, 0, 0x200, 0x1A0, 1, -1);
    MsSetDrawData(1, 0, 0, 0x200, 0x1A0);
    Sg_AccSetAlpha(0x28, 0x14);

    call_EgoVec_init(&s0->fD0, &g_sym_0b50);
    s0->fD0.v.x = 1.0f;
    s0->fD0.v.w = 1.0f;
    s0->fD0.v.z = 0.0f;
    s0->fD0.v.y = -15.0f;

    call_EgoVec_init(&s0->f100, &g_sym_0b50);
    s0->f100.v.x = 1.0f;
    s0->f100.v.y = 1.0f;
    s0->f100.v.z = 1.0f;
    s0->f100.v.w = 1000.0f;

    call_EgoIVec_init(&s0->f130, &g_sym_0b50);
    s0->f130.v.x = 0x1000;
    s0->f130.v.y = -0x1000;
    s0->f130.v.z = 0;
    call_EgoStdMat_init(&s0->f160, &g_sym_0b50, a1, &s0->fD0, &s0->f130, &s0->f100);

    call_fn_01b12fe0(s0->f30, &g_sym_0b50, &s0->f160);
    s0->f60 = 0.0f;
    s0->f64 = 0.0f;
    s0->f68 = -10.0f;

    call_fn_01b12fe0(s0->f80, &g_sym_0b50, &s0->f160);

    s0->f24 = s0->f30;
    s0->f28 = s0->f80;
    s0->f2C = a1;
    s0->fB0 = 0;
    s0->fB4 = 0;
    s0->fB8 = 0;
    s0->f1C = 0;
}
