/* 09522: Jecht Bomber, task of the hit: the target shakes, is pressed down and springs back. */
#include "scene.h"
#include "shared/battle/resident_api.h"

static inline void jecht_bomber_hit_step(EgoTaskCall *call, HitEffect *w)
{
    switch (w->state) {
    case 0:
        w->state++;
        w->squash = 1.0f;
        w->timer = 6;
        w->delay = 0;
        w->direction = 0;
        /* fallthrough */
    case 1:
        w->squash += (float)(1 - (w->direction & 1) * 2) * 0.05f;
        if (++w->delay > 0) {
            w->delay = 0;
            w->direction++;
        }
        if (w->timer > 0) {
            break;
        }
        w->state = 20;
        jecht_bomber_hit_step(call, w);
        return;

    case 20:
        w->timer = 25;
        w->speed = 0.15f;
        w->state = 21;
        /* fallthrough */
    case 21:
        w->speed -= 0.02f;
        if (w->speed <= 0.0f) {
            w->state = 10;
            jecht_bomber_hit_step(call, w);
            return;
        }
        w->squash -= w->speed;
        break;

    case 10:
        w->delay = 0;
        w->state = 11;
        w->direction = 0;
        /* fallthrough */
    case 11:
        w->squash += (float)(1 - (w->direction & 1) * 2) * 0.03f;
        if (++w->delay > 0) {
            w->delay = 0;
            w->direction++;
        }
        if (w->timer > 0) {
            break;
        }
        w->state = 30;
        jecht_bomber_hit_step(call, w);
        return;

    case 30:
        w->reaction = 10;
        w->state = 31;
        /* fallthrough */
    case 31:
        w->squash += 0.05f;
        if (w->squash >= 1.0f) {
            w->squash = 1.0f;
            w->state = 10000;
            jecht_bomber_hit_step(call, w);
            return;
        }
        break;

    case 10000:
        ego_task_unlink(call->task);
        w->state = 20000;
        break;
    }

    switch (w->reaction) {
    case 0:
        MsEffectSetMotion(w->target->id, 24);
        w->reaction++;
        break;
    case 1:
        if (MsEffectCheckMotion(w->target->id) != 0) {
            MsEffectSetMotion(w->target->id, 25);
            w->reaction++;
        }
        break;
    case 10:
        MsSetDamage(g_caster_id, w->target->id, 0);
        w->reaction++;
        break;
    }

    w->timer--;
    w->origin.v.y = w->groundY - w->height * (1.0f - w->squash);
}

void jecht_bomber_hit_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */

    jecht_bomber_hit_step(call, call->context);
}
