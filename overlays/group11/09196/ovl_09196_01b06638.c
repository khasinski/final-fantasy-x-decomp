#include "common.h"
#include "ego_init.h"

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

extern EgoTaskTag g_task_tag;
extern EgoNode g_viewport_parent_root;

extern void anima_summon_viewport_task(EgoTaskCall *);
extern void EgoRtPos2_init(void *);

extern s32 MsCameraGet(s32, s32, s32);
extern void MsSetScreenInfo(s32, s32, s32);
extern void MsSetScreenData(s32, s32, s32, s32, s32, s32, s32);
extern void MsSetDrawData(s32, s32, s32, s32, s32);
extern void Sg_AccSetAlpha(s32, s32);

static __inline__ void call_fn_01b12fe0(void *obj, EgoNode *ring, EgoStdMat *parent) {
    struct {
        void *obj;
        EgoNode *ring;
        EgoStdMat *parent;
    } m;
    m.obj = obj;
    m.ring = ring;
    m.parent = parent;
    EgoRtPos2_init(&m);
}

void anima_summon_viewport_start(Obj6638 *s0, EgoStdMat *a1) {
    ego_task_init(&s0->task, anima_summon_viewport_task, s0);
    ego_task_push_back(&g_task_tag, &s0->task);

    s0->f20 = MsCameraGet(1, 1, 7);
    MsSetScreenInfo(0, 1, 0);
    MsSetScreenInfo(1, 1, 1);
    MsSetScreenData(0, 0, 0, 0x200, 0x1A0, 0, -1);
    MsSetDrawData(0, 0, 0, 0x200, 0x1A0);
    MsSetScreenData(1, 0, 0, 0x200, 0x1A0, 1, -1);
    MsSetDrawData(1, 0, 0, 0x200, 0x1A0);
    Sg_AccSetAlpha(0x28, 0x14);

    ego_vec_init(&s0->fD0, &g_viewport_parent_root);
    s0->fD0.v.x = 1.0f;
    s0->fD0.v.w = 1.0f;
    s0->fD0.v.z = 0.0f;
    s0->fD0.v.y = -15.0f;

    ego_vec_init(&s0->f100, &g_viewport_parent_root);
    s0->f100.v.x = 1.0f;
    s0->f100.v.y = 1.0f;
    s0->f100.v.z = 1.0f;
    s0->f100.v.w = 1000.0f;

    ego_ivec_init(&s0->f130, &g_viewport_parent_root);
    s0->f130.v.x = 0x1000;
    s0->f130.v.y = -0x1000;
    s0->f130.v.z = 0;
    ego_std_mat_init(&s0->f160, &g_viewport_parent_root, a1, &s0->fD0, &s0->f130, &s0->f100);

    call_fn_01b12fe0(s0->f30, &g_viewport_parent_root, &s0->f160);
    s0->f60 = 0.0f;
    s0->f64 = 0.0f;
    s0->f68 = -10.0f;

    call_fn_01b12fe0(s0->f80, &g_viewport_parent_root, &s0->f160);

    s0->f24 = s0->f30;
    s0->f28 = s0->f80;
    s0->f2C = a1;
    s0->fB0 = 0;
    s0->fB4 = 0;
    s0->fB8 = 0;
    s0->f1C = 0;
}
