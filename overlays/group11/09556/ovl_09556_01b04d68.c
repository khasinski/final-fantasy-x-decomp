#include "razzia.h"
#include "externs.h"

void razzia_slash_ring_task(EgoTaskCall *call)
{
    RazziaSlashRing *o = call->context;
    EgoFloat4 color; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */

retry:
    switch (o->state) {
    case 0:
        o->timer = 8;
        o->state++;
        /* fallthrough */
    case 1:
        if (o->timer <= 0) {
            ego_part_init(&o->particle, &D_01B00908, &o->transform, D_01B11CDC, &D_01B11CB0, 5);
            o->state++;
        }
        break;
    case 2:
        if (o->particle.flags & 4) {
            o->state = 10000;
            goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        o->state = 20000;
        break;
    }

    o->timer--;
}
