#include "common.h"
#include "p6_overlay.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    EgoTask task;           /* 0x000 */
    float f18;              /* 0x018 */
    float f1C;              /* 0x01C */
    u8 pad20[0x160];
    EgoStdMat f180;         /* 0x180 (f180.order = 0x2CC) */
    EgoIVec f2D0;           /* 0x2D0 (v.x/y/z = 0x2F0/0x2F4/0x2F8) */
    u8 pad300[0x30];
    EgoVec f330;            /* 0x330 (v = 0x350..0x35C) */
    EgoVec f360;            /* 0x360 (v = 0x380..0x38C) */
    u8 f390[0x1C];          /* 0x390 */
    u8 f3AC;                /* 0x3AC */
} Obj6A10;

extern u8 g_sym_0b00[];
extern u8 g_sym_0b40[];
extern u8 g_sym_0b70[];
extern u8 g_sym_2580[];
extern u8 g_sym_2640[];

extern void anima_summon_event_camera_task(void);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void fn_01b11310(void *);
extern void fn_01b0f5a0(void *);
extern void EgoCamMat_init(void *);
extern void EgdBlur_init_zero_flag(void *);
extern void EgdBlur2_init(void *);
extern void fn_01b0e8e8(void *);

extern void MsCameraGetPosNow(s32, float *);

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

static __inline__ void call_EgoIVec_init(EgoIVec *obj, EgoNode *parent) {
    struct {
        EgoIVec *obj;
        EgoNode *parent;
    } m;
    m.obj = obj;
    m.parent = parent;
    fn_01b11310(&m);
}

static __inline__ void call_EgoVec_init(EgoVec *obj, EgoNode *parent) {
    struct {
        EgoVec *obj;
        EgoNode *parent;
    } m;
    m.obj = obj;
    m.parent = parent;
    fn_01b0f5a0(&m);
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
    fn_01b12760(&m);
}

static __inline__ void call_EgoCamMat_init(
    void *a, void *b, void *c, void *d, void *e,
    void *f, void *g, void *h, void *i, void *j
) {
    void *m[10];
    m[0] = a;
    m[1] = b;
    m[2] = c;
    m[3] = d;
    m[4] = e;
    m[5] = f;
    m[6] = g;
    m[7] = h;
    m[8] = i;
    m[9] = j;
    EgoCamMat_init(m);
}

static __inline__ void call_EgdBlur_init_zero_flag(void *a, void *b) {
    void *m[2];
    m[0] = a;
    m[1] = b;
    EgdBlur_init_zero_flag(m);
}

static __inline__ void call_EgdBlur2_init(void *a, void *b, void *c, void *d) {
    void *m[4];
    m[0] = a;
    m[1] = b;
    m[2] = c;
    m[3] = d;
    EgdBlur2_init(m);
}

static __inline__ void call_fn_01b0e8e8(void *a, void *b) {
    void *m[2];
    m[0] = a;
    m[1] = b;
    fn_01b0e8e8(m);
}

void anima_summon_event_camera_start(Obj6A10 *s0) {
    call_EgoTask_init(&s0->task, anima_summon_event_camera_task, s0);
    call_EgoTaskTag_push_back((EgoNode *)g_sym_0b00, &s0->task);

    call_EgoIVec_init(&s0->f2D0, (EgoNode *)g_sym_0b20);
    s0->f2D0.v.x = 0;
    s0->f2D0.v.y = 0;
    s0->f2D0.v.z = 0;
    call_EgoStdMat_init(
        &s0->f180, (EgoNode *)g_sym_0b20, (EgoStdMat *)g_sym_0de0,
        (EgoVec *)g_sym_0860, &s0->f2D0, (EgoVec *)g_sym_0890
    );

    s0->f180.order = 1;
    call_EgoVec_init(&s0->f330, (EgoNode *)g_sym_0b20);
    MsCameraGetPosNow(1, &s0->f330.v.x);
    s0->f330.v.w = 1.0f;

    call_EgoVec_init(&s0->f360, (EgoNode *)g_sym_0b20);
    MsCameraGetPosNow(0, &s0->f360.v.x);
    s0->f360.v.w = 1.0f;

    call_EgoCamMat_init(g_sym_0b70, g_sym_0b20, g_sym_08f0, 0, 0, 0, &s0->f360, g_sym_1fc0, &s0->f330, g_sym_08f0);
    *(float *)(g_sym_0b70 + 0x170) = 1.0f;

    call_EgdBlur_init_zero_flag(s0->f390, g_sym_0b40);
    s0->f3AC = 1;

    call_EgdBlur2_init(g_sym_2640, g_sym_0b40, g_sym_22f0, g_sym_08f0);

    yiSetDrawMask(yiGetDrawMask() & ~4U);

    call_fn_01b0e8e8(g_sym_2580, g_sym_0b40);

    s0->f18 = s0->f1C = 0.0f;
    g_sym_0b18 = 0;
}
