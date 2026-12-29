#include "shot_work.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"

extern void MsEffectEndMotion(s32, s32);

/* Task for the motions of the caster, who jumps, kicks the meteor and lands at the start again. */
void jecht_shot_caster_motion_task(EgoTaskCall *call)
{
    EgoFloat4 v;
    CasterMotion *w = call->context;

again:
    switch (w->state) {
    case 0:
        sceVu0CopyVector(&w->start, &w->frame->positionNode->v);
        w->timer = 30;
        w->state++;
        /* fallthrough */
    case 1:
        if (w->timer <= 0) {
            MsEffectSetMotion(w->actor->id, 0xE2);
            w->state++;
        }
        break;
    case 2:
        if (MsEffectCheckMotion(w->actor->id)) {
            w->state = 30;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 30:
        MsEffectSetMotion(w->actor->id, 0xE3);
        w->timer = 130;
        w->state++;
        break;
    case 31:
        if (w->timer <= 0) {
            MsEffectSetMotion(w->actor->id, 0xE4);
            w->state++;
        }
        break;
    case 32:
        if (MsEffectCheckMotion(w->actor->id)) {
            ego_chr_set_hide(w->actor, 1);
            w->state = 10;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10:
        w->timer = 75;
        w->state++;
        /* fallthrough */
    case 11:
        if (w->timer <= 0) {
            w->frame->positionNode->v.y += 42.5f;
            ego_chr_set_hide(w->actor, 0);
            MsEffectSetMotion(w->actor->id, 0xE5);
            w->angle = 0x10000;
            w->turn = -0xE00;
            w->startAngle = w->frame->rotationNode->v.y;
            w->forward = 2000.0f;
            w->up = 1000.0f;
            w->timer = 40;
            w->state++;
        }
        break;
    case 12:
        if (w->timer <= 0) {
            w->angle += w->turn;
            w->turn *= 0.95f;
            v.x = 0.0f;
            v.y = w->up;
            v.z = w->forward;
            v.w = 0.0f;
            sceVu0ApplyMatrix(&v, w->frame->worldMatrix, &v);
            sceVu0AddVector(&w->frame->positionNode->v, &w->frame->positionNode->v, &v);
            w->forward *= 0.7f;
            w->up *= 0.7f;
            if (w->angle <= 0) {
                w->timer = 40;
                w->turn = 40;
                w->angle = 0;
                w->frame->rotationNode->v.y = w->startAngle;
                w->state++;
            }
        }
        break;
    case 13:
        w->angle += 0x30000 / w->turn;
        w->frame->rotationNode->v.y = w->startAngle + w->angle;
        if (w->timer <= 0) {
            w->state++;
        }
        break;
    case 14:
        if (MsEffectCheckMotion(w->actor->id)) {
            ego_chr_set_hide(w->actor, 1);
            w->state = 10000;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        sceVu0CopyVector(&w->frame->positionNode->v, &w->start);
        w->timer = 260;
        w->state++;
        break;
    case 10001:
        if (w->timer <= 0) {
            MsEffectSetMotion(w->actor->id, 0xE6);
            w->state++;
        }
        break;
    case 10002:
        if (MsEffectCheckMotion(w->actor->id)) {
            ego_chr_clear_org_mtx(w->actor);
            MsEffectEndMotion(w->actor->id, 0);
            ego_task_unlink(call->task);
            w->state = 20000;
        }
        break;
    }
    w->timer--;
}
