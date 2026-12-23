#include "common.h"

typedef struct S7438Obj {
    u8 pad00[0x10];
    u8 s10[0x18];
    s32 s28;
    u8 pad2C[4];
    s32 s30;
    u8 pad34[0x14];
    void *p48;
    void *p4C;
} S7438Obj;

extern void jecht_shot_caster_motion_task(void);
extern void EgoTask_init(void *a0);
extern void EgoTaskTag_push_back(void *a0);
extern u8 D_01B00B80[];

void jecht_shot_caster_motion_start(S7438Obj *a0, void *a1, void *a2)
{
    u8 pad00[0x10];
    void *m[4];
    void **s1 = m;

    (void)pad00;
    s1[1] = jecht_shot_caster_motion_task;
    m[0] = a0->s10;
    m[2] = a0;
    EgoTask_init(s1);

    m[0] = D_01B00B80;
    m[1] = a0->s10;
    EgoTaskTag_push_back(s1);

    a0->p4C = a2;
    a0->p48 = a1;
    a0->s30 = 0;
    a0->s28 = 0;
}
