#include "common.h"

typedef struct S6960Obj {
    u8 pad00[0x18];
    s32 s18;
    u8 pad1C[0x86C];
    void *p888;
    void *p88C;
} S6960Obj;

extern void jecht_shot_camera_task(void);
extern void EgoTask_init(void *a0);
extern void EgoTaskTag_push_back(void *a0);
extern u8 D_01B00B80[];

void jecht_shot_camera_start(S6960Obj *a0, void *a1, void *a2)
{
    void *m[4];

    m[0] = a0;
    m[1] = jecht_shot_camera_task;
    m[2] = a0;
    EgoTask_init(m);

    m[0] = D_01B00B80;
    m[1] = a0;
    EgoTaskTag_push_back(m);

    a0->p88C = a2;
    a0->p888 = a1;
    a0->s18 = 0;
}
