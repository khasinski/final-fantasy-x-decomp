#include "draws_sword_tasks.h"
#include "ovl_resident.h"

void draws_sword_fp_enable_task(EgoTaskCall *call)
{
    FpEnableWork *work = call->context;

retry:
    switch (work->state) {
    case 0:
        work->timer = 119;
        work->state++;
    case 1:
        if (work->timer <= 0) {
            work->state = 10;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10:
        pppFpIDon(g_fp_id_pairs[work->index].second);
        ego_task_unlink(call->task);
        work->state = 20000;
        break;
    }
    work->timer--;
}
