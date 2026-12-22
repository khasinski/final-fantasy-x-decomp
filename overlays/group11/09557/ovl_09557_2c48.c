#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    int state;
    int timer;
    u8 pad20[0x10];
    u8 v30[0x20];
    int w50;
    int w54;
    u8 pad58[0x290];
    int flags;
} Obj9557_09557_2c48;

typedef struct {
    void *p0;
    void *p4;
    void *p8;
} Msg3_09557_2c48;


typedef struct {
    void *p0;
    Obj9557_09557_2c48 *o;
} TaskArg_09557_2c48;

extern void func_01B029E8(void);

void func_01B02C48(Obj9557_09557_2c48 *o, int a1, int a2, void *a3)
{
    Msg3_09557_2c48 m;
    m.p0 = o;
    m.p4 = (void *)func_01B029E8;
    m.p8 = o;
    EgoTask_init(&m);
    m.p0 = D_01B00A10;
    m.p4 = o;
    EgoTaskTag_push_back(&m);
    sceVu0CopyVector(o->v30, a3);
    o->w54 = a2;
    o->w50 = a1;
    o->state = 0;
}

void func_01B02CD8(TaskArg_09557_2c48 *a)
{
    Obj9557_09557_2c48 *o = a->o;
retry:
    switch (o->state) {
    case 0:
        if (o->flags & 4) {
            o->state = 10000;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 10000:
        {
            struct { u8 pad[0x10]; void *t; } s;
            s.t = a->p0;
            EgoListItm_unlink(&s.t);
            o->state = 20000;
        }
        break;
    }
    o->timer--;
}
