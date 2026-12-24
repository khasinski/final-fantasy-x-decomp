#include "total_annihilation.h"
#include "ovl_resident.h"

void total_annihilation_damage_seq_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */
    DamageSequence *w = call->context;

retry:
    switch (w->state) {
    case 0:
        w->timer = 90;
        w->state = 1;
        /* fallthrough */
    case 1:
        if (w->timer <= 0) {
            w->state = 10;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10:
        w->interval = 112 / w->pending;
        w->state = 11;
        w->timer = 0;
        /* fallthrough */
    case 11:
        if (w->timer <= 0) {
            int target;
            int i;
            float probability = frnd() - 0.99f;

            target = 0;
            while (target < w->targets->count - 1 && !(probability < w->probs[target])) {
                probability -= w->probs[target];
                target++;
            }
            MsSetDamage(g_caster_id, w->targets->chrs[target].id, 6);
            if (--w->pending <= 0) {
                w->state = 10000;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            w->weights[target]--;
            for (i = 0; i < w->targets->count; i++) {
                w->probs[i] = (float)w->weights[i] / w->pending;
            }
            w->timer = w->interval;
        }
        break;

    case 10000:
        ego_task_unlink(call->task);
        ego_task_free(call->task);
        w->state = 20000;
        break;
    }
    w->timer--;
}
