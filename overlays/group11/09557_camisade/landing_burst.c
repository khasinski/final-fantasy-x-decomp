#include "attack_objects.h"

static inline void camisade_landing_burst_step(EgoTaskCall *call, Burst *burst)
{
    switch (burst->state) {
    case 0:
        if (burst->part.flags & 4) {
            burst->state = 10000;
            camisade_landing_burst_step(call, burst);
            return;
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        burst->state = 20000;
        break;
    }
    burst->timer--;
}

void camisade_landing_burst_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */

    camisade_landing_burst_step(call, call->context);
}
