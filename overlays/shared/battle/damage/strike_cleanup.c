#include "multi_hit.h"

/* Task of one hit whose damage was set at its start. */
void ego_multi_hit_strike_cleanup_task(EgoTaskCall *call)
{
    MultiHitStrike *strike = call->context;

    strike->time += 1.0f / 30.0f;
    if (strike->state != 0) {
        return;
    }
    if ((strike->part.flags & 4) == 0) {
        return;
    }
    ego_vec_detach(&strike->position);
    ego_vec_free(&strike->position);
    ego_vec_detach(&strike->scale);
    ego_vec_free(&strike->scale);
    ego_std_mat_detach(&strike->transform);
    ego_std_mat_free(&strike->transform);
    ego_se_detach_thunk(&strike->se);
    ego_se_free_thunk(&strike->se);
    ego_task_unlink(call->task);
    strike->state = 255;
}
