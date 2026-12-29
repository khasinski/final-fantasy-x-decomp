#include "blade_work.h"
#include "shared/battle/resident_api.h"

void draws_sword_fp_enable_task(EgoTaskCall *call)
{
    FpEnableWork *work = call->context;

    switch (work->state) {
    case 0:
        work->timer = 119;
        work->state++;
    case 1:
        if (work->timer <= 0) {
            work->state = 10;
            draws_sword_fp_enable_task(call);
            return;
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
