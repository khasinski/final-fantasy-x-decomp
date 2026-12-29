#include "blade_work.h"
#include "shared/battle/resident_api.h"

extern EgoTaskTag g_task_tag;

void draws_sword_fp_enable_start(FpEnableWork *work, int index)
{
    ego_task_init(&work->task, draws_sword_fp_enable_task, work);
    ego_task_push_back(&g_task_tag, &work->task);
    pppFpIDon(g_fp_id_pairs[index].first);
    work->index = index;
    work->state = 0;
}
