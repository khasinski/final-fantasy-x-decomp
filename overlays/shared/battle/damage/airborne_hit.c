#include "shared/particle/burst_work.h"
#include "shared/battle/resident_api.h"

/* Task of one hit without a second particle, for a flying target (shared by 09455, 09662 and 09718). */

extern int g_caster_id;

void ego_multi_hit_strike_damage_task_025s(EgoTaskCall *call)
{
    MultiHitBurst *burst = call->context;

    burst->time += 1.0f / 30.0f;
    switch (burst->state) {
    case 0:
        if (burst->time >= 0.25f) {
            MsSetDamage(g_caster_id, burst->target->id, 32);
            burst->state++;
        }
        break;
    case 1:
        if (burst->strike.flags & 4) {
            ego_vec_detach(&burst->strikePosition);
            ego_vec_free(&burst->strikePosition);
            ego_vec_detach(&burst->strikeScale);
            ego_vec_free(&burst->strikeScale);
            ego_std_mat_detach(&burst->strikeTransform);
            ego_std_mat_free(&burst->strikeTransform);
            ego_se_detach(&burst->se);
            ego_se_free(&burst->se);
            ego_task_unlink(call->task);
            burst->state = 255;
        }
        break;
    }
}
