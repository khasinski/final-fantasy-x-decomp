/* Task of one hit: the damage after DAMAGE_TIME seconds, the end of the slot with the end of the particle.
 * The including file defines STRIKE_TASK and DAMAGE_TIME. */
#include "multi_hit.h"
#include "shared/battle/resident_api.h"

extern int g_caster_id;

void STRIKE_TASK(EgoTaskCall *call)
{
    MultiHitStrike *strike = call->context;

    strike->time += 1.0f / 30.0f;
    switch (strike->state) {
    case 0:
        if (strike->time >= DAMAGE_TIME) {
            MsSetDamage(g_caster_id, strike->target->id, 32);
            strike->state++;
        }
        break;
    case 1:
        if (strike->part.flags & 4) {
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
        break;
    }
}
