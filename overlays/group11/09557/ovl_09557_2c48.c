#include "camisade.h"
#include "ovl_resident.h"

void camisade_cindy_anim_start(CasterMotion *motion, EgoChr *caster, EgoVec *position, EgoFloat4 *start)
{
    ego_task_init(&motion->task, camisade_cindy_anim_task, motion);
    ego_task_push_back(&D_01B00A10, &motion->task);
    sceVu0CopyVector(&motion->start, start);
    motion->position = position;
    motion->caster = caster;
    motion->state = 0;
}

void camisade_leap_burst_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */
    Burst *burst = call->context;

retry:
    switch (burst->state) {
    case 0:
        if (burst->part.flags & 4) {
            burst->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        burst->state = 20000;
        break;
    }
    burst->timer--;
}
