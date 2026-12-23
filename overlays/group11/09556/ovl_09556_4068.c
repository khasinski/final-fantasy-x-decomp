#include "common.h"

typedef struct {
    u8 pad00[0x18];
    int f18;
    int f1C;
    void *p20;
} Obj3E30;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
    void *a3;
} Msg3E30_09556_4068;

extern u8 D_01B00B80[];
extern void razzia_sandy_anim_task(void *);
extern void EgoTask_init(Msg3E30_09556_4068 *);
extern void EgoTaskTag_push_back(Msg3E30_09556_4068 *);

void razzia_sandy_anim_start(Obj3E30 *a0, void *a1)
{
    Msg3E30_09556_4068 m;

    m.a0 = a0;
    m.a1 = razzia_sandy_anim_task;
    m.a2 = a0;
    EgoTask_init(&m);

    m.a0 = D_01B00B80;
    m.a1 = a0;
    EgoTaskTag_push_back(&m);

    a0->p20 = a1;
    a0->f18 = 0;
}
