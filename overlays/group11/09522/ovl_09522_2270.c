/* 09522 unique setup function (380 B). */
#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    u32 w18;
    u32 w1C;
    u8 pad20[0x0C];
    float f2C;
    u8 pad30[4];
    float f34;
    float f38;
    u8 pad3C[4];
    void *p40;
    u8 pad44[0x0C];
    u8 sub50[0x20];
    u8 sub70[4];
    float f74;
    u8 pad78[8];
    u8 sub80[0x20];
    u8 subA0[4];
    float fA4;
    u8 padA8[4];
    float fAC;
    u8 subB0[0x20];
    u8 subD0[0x10];
    u8 subE0[0x10];
} OvlObj2270;

extern u8 jecht_bomber_hit_task[];

extern void EgoChr_get_pos_thunk(void *);
extern void EgoChr_get_scale_thunk(void *);
extern void EgoChr_set_org_mtx_thunk(void *);
extern float MsGetChrBtlPosHeight(int);

void jecht_bomber_hit_start(OvlObj2270 *s0, u8 *s2)
{
    void *a[4];
    void *b[6];
    u8 *s6 = s0->sub80;
    u8 *s5 = s0->subB0;
    u8 *s4 = s0->sub50;
    u8 *s3 = s0->subE0;
    u8 *s1;

    a[0] = s0;
    a[1] = jecht_bomber_hit_task;
    a[2] = s0;
    EgoTask_init(a);

    a[0] = g_task_tag;
    a[1] = s0;
    EgoTaskTag_push_back(a);

    s1 = g_scene_root;
    a[0] = s6;
    a[1] = s1;
    EgoVec_init(a);

    a[0] = s2;
    a[1] = s0->subA0;
    EgoChr_get_pos_thunk(a);

    s0->f34 = s0->fA4;
    s0->fAC = 1.0f;

    a[0] = s5;
    a[1] = s1;
    EgoIVec_init(a);

    a[0] = s2;
    a[1] = s0->subD0;
    EgoChr_get_yaw16_thunk(a);

    a[0] = s4;
    a[1] = s1;
    EgoVec_init(a);

    a[0] = s2;
    a[1] = s0->sub70;
    EgoChr_get_scale_thunk(a);

    {
        u8 **p = (u8 **)b;
        s0->f38 = s0->f74;
        *(u8 **)&b[0] = s3;
        p[1] = s1;
        p[2] = g_root_mat;
        b[3] = s6;
        b[4] = s5;
        b[5] = s4;
        EgoStdMat_init(p);
    }

    a[0] = s2;
    a[1] = s3;
    EgoChr_set_org_mtx_thunk(a);

    s0->f2C = MsGetChrBtlPosHeight(*(int *)(s2 + 0x54));
    s0->p40 = s2;
    s0->w1C = 0;
    s0->w18 = 0;
}
