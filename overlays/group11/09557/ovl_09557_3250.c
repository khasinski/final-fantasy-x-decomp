#include "camisade.h"

void camisade_landing_burst_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */
    Burst *burst = call->context;

retry:
    switch (burst->state) {
    case 0:
        if (burst->part.flags & 4) {
            burst->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        burst->state = 20000;
        break;
    }
    burst->timer--;
}
