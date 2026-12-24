#include "common.h"
#include "ego_init.h"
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
extern u8 g_camera_mat[];
extern u8 g_bg_light[];
extern u8 g_screen_blur[];

extern void anima_summon_event_camera_task(EgoTaskCall *);
extern void EgoCamMat_init(void *);
extern void EgdBlur_init_zero_flag(void *);
extern void EgdBlur2_init(void *);
extern void EgoBgVal_init(void *);

extern void MsCameraGetPosNow(s32, float *);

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
    EgoBgVal_init(m);
}

void anima_summon_event_camera_start(Obj6A10 *s0) {
    ego_task_init(&s0->task, anima_summon_event_camera_task, s0);
    ego_task_push_back((EgoTaskTag *)g_sym_0b00, &s0->task);

    ego_ivec_init(&s0->f2D0, (EgoNode *)g_sym_0b20);
    s0->f2D0.v.x = 0;
    s0->f2D0.v.y = 0;
    s0->f2D0.v.z = 0;
    ego_std_mat_init(
        &s0->f180, (EgoNode *)g_sym_0b20, (EgoStdMat *)g_sym_0de0,
        (EgoVec *)g_sym_0860, &s0->f2D0, (EgoVec *)g_sym_0890
    );

    s0->f180.order = 1;
    ego_vec_init(&s0->f330, (EgoNode *)g_sym_0b20);
    MsCameraGetPosNow(1, &s0->f330.v.x);
    s0->f330.v.w = 1.0f;

    ego_vec_init(&s0->f360, (EgoNode *)g_sym_0b20);
    MsCameraGetPosNow(0, &s0->f360.v.x);
    s0->f360.v.w = 1.0f;

    call_EgoCamMat_init(g_camera_mat, g_sym_0b20, g_sym_08f0, 0, 0, 0, &s0->f360, g_sym_1fc0, &s0->f330, g_sym_08f0);
    *(float *)(g_camera_mat + 0x170) = 1.0f;

    call_EgdBlur_init_zero_flag(s0->f390, g_sym_0b40);
    s0->f3AC = 1;

    call_EgdBlur2_init(g_screen_blur, g_sym_0b40, g_sym_22f0, g_sym_08f0);

    yiSetDrawMask(yiGetDrawMask() & ~4U);

    call_fn_01b0e8e8(g_bg_light, g_sym_0b40);

    s0->f18 = s0->f1C = 0.0f;
    g_sym_0b18 = 0;
}
