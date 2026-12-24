/* 09522 state machine 1 (808 B). */
#include "jecht_bomber.h"
#include "ovl_resident.h"

extern int g_caster_id;

void jecht_bomber_hit_task(EgoTaskCall *call)
{
    JechtBomberHit *hit = call->context;
    EgoFloat4 color; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */

again:
    switch (hit->state) {
    case 0:
        hit->state++;
        hit->stretch = 1.0f;
        hit->timer = 6;
        hit->shakeFrames = 0;
        hit->shakeCount = 0;
        /* fallthrough */

    case 1:
        hit->stretch += (float)(1 - ((hit->shakeCount & 1) << 1)) * 0.05f;
        if (++hit->shakeFrames > 0) {
            hit->shakeFrames = 0;
            hit->shakeCount++;
        }
        if (hit->timer > 0) {
            break;
        }
        hit->state = 20;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 20:
        hit->timer = 25;
        hit->pressSpeed = 0.15f;
        hit->state = 21;
        /* fallthrough */

    case 21:
        hit->pressSpeed -= 0.02f;
        if (hit->pressSpeed <= 0.0f) {
            hit->state = 10;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        hit->stretch -= hit->pressSpeed;
        break;

    case 10:
        hit->shakeFrames = 0;
        hit->state = 11;
        hit->shakeCount = 0;
        /* fallthrough */

    case 11:
        hit->stretch += (float)(1 - ((hit->shakeCount & 1) << 1)) * 0.03f;
        if (++hit->shakeFrames > 0) {
            hit->shakeFrames = 0;
            hit->shakeCount++;
        }
        if (hit->timer > 0) {
            break;
        }
        hit->state = 30;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 30:
        hit->motionState = 10;
        hit->state = 31;
        /* fallthrough */

    case 31:
        hit->stretch += 0.05f;
        if (hit->stretch >= 1.0f) {
            hit->stretch = 1.0f;
            hit->state = 10000;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        ego_task_unlink(call->task);
        hit->state = 20000;
        break;
    }

    switch (hit->motionState) {
    case 0:
        MsEffectSetMotion(hit->target->id, 24);
        hit->motionState++;
        break;

    case 1:
        if (MsEffectCheckMotion(hit->target->id) != 0) {
            MsEffectSetMotion(hit->target->id, 25);
            hit->motionState++;
        }
        break;

    case 10:
        MsSetDamage(g_caster_id, hit->target->id, 0);
        hit->motionState++;
        break;
    }

    hit->timer--;
    hit->position.v.y = hit->groundY - hit->height * (1.0f - hit->stretch);
}
