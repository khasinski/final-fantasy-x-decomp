#include "shot_work.h"
#include "shared/battle/resident_api.h"

extern EgoTaskTag g_task_tag;
extern int g_effect_id;                  /* the command */

extern void MsEffectEndMotion(s32, s32);

/* Motions of a target: hit, knocked down, and the end with the damage. */
void jecht_shot_target_hit_task(EgoTaskCall *call)
{
    TargetHit *w = call->context;

    switch (w->state) {
    case 0:
        if (MsEffectCheckMotion(w->target->id)) {
            MsEffectSetMotion(w->target->id, 24);
            w->state++;
        }
        break;
    case 50:
        MsEffectSetMotion(w->target->id, 64);
        w->state++;
        break;
    case 51:
        if (MsEffectCheckMotion(w->target->id)) {
            MsEffectSetMotion(w->target->id, 24);
            w->state++;
        }
        break;
    case 1:
    case 52:
        if (MsEffectCheckMotion(w->target->id)) {
            MsEffectSetMotion(w->target->id, 25);
            w->state++;
        }
        break;
    case 10000:
        MsSetDamage(g_effect_id, w->target->id, 2);
        MsDamageSetMotion(w->target->id, 15, 1);
        w->state++;
        /* fallthrough */
    case 10001:
        if (MsEffectCheckMotion(w->target->id)) {
            MsEffectEndMotion(w->target->id, 0);
            MsEffectEndMotion(w->target->id, 5);
            ego_task_unlink(call->task);
            w->state = 20000;
        }
        break;
    }
    w->timer--;
}

void jecht_shot_target_hit_start(TargetHit *w, EgoChr *target)
{
    ego_task_init(&w->task, jecht_shot_target_hit_task, w);
    ego_task_push_back(&g_task_tag, &w->task);
    MsEffectSetMotion(target->id, 64);
    w->target = target;
    w->state = 0;
}
