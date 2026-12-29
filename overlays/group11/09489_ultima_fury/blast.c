#include "blast.h"
#include "shared/battle/resident_api.h"

extern int g_caster_id;

void ultima_fury_blast_task(EgoTaskCall *call)
{
    UltimaFuryBlast *blast = call->context;
    int i;

    switch (blast->state) {
    case 0:
        if (blast->timer < 90) {
            break;
        }
        for (i = 0; i < blast->targets->count; i++) {
            MsSetDamage(g_caster_id, blast->targets->chrs[i].id, 0x20);
        }
        blast->state++;
        break;
    case 1:
        if (blast->part.flags & 4) {
            ego_vec_detach(&blast->position);
            ego_vec_free(&blast->position);
            ego_vec_detach(&blast->scale);
            ego_vec_free(&blast->scale);
            ego_std_mat_detach(&blast->transform);
            ego_std_mat_free(&blast->transform);
            ego_se_detach_thunk(&blast->se);
            ego_se_free_thunk(&blast->se);
            ego_task_unlink(call->task);
            blast->state = 0xFF;
        }
        break;
    }
    blast->timer++;
}
