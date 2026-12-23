#include "common.h"

typedef struct {
    u8 pad00[0x18];
    int state;
    int timer;
    u8 pad20[0x2C8];
    int flags;
} Obj9557_09557_3250;

typedef struct {
    void *p0;
    Obj9557_09557_3250 *o;
} TaskArg_09557_3250;

extern void EgoListItm_unlink(void *);

void camisade_landing_burst_task(TaskArg_09557_3250 *a)
{
    Obj9557_09557_3250 *o = a->o;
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
