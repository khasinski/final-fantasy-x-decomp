#include "draws_sword_tasks.h"
#include "ovl_resident.h"

void draws_sword_aura_fp_task(EgoTaskCall *call)
{
    AuraFpWork *work = call->context;

retry:
    switch (work->state) {
    case 0:
        work->timer = 20;
        work->state++;
    case 1:
        if (work->timer <= 0) {
            work->state = 10;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10:
        pppFpIDon(21);
        pppFpIDon(22);
        ego_task_unlink(call->task);
        work->state = 20000;
        break;
    }
    work->timer--;
}
