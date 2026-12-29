#include "scene.h"
#include "shared/battle/resident_api.h"

void total_annihilation_damage_seq_start(DamageSequence *w, EgoTgts *targets)
{
    int unused;
    int i;
    float total;

    ego_task_init(&w->task, total_annihilation_damage_seq_task, w);
    ego_task_push_back(&g_task_tag, &w->task);

    w->pending = 0;
    for (i = 0; i < targets->count; i++) {
        EgoChr *target = &targets->chrs[i];

        w->weights[i] = MsGetDamageInfo(g_caster_id, target->id, &unused, &unused, &unused) - 2;
        w->pending += w->weights[i];
    }
    total = w->pending;
    for (i = 0; i < targets->count; i++) {
        w->probs[i] = (float)w->weights[i] / total;
    }
    w->targets = targets;
    w->state = 0;
}
