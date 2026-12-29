#include "attack_objects.h"
#include "shared/battle/resident_api.h"

void camisade_cindy_anim_start(CasterMotion *motion, EgoChr *caster, EgoVec *position, EgoFloat4 *start)
{
    ego_task_init(&motion->task, camisade_cindy_anim_task, motion);
    ego_task_push_back(&g_task_tag, &motion->task);
    sceVu0CopyVector(&motion->start, start);
    motion->position = position;
    motion->caster = caster;
    motion->state = 0;
}

static inline void camisade_leap_burst_step(EgoTaskCall *call, Burst *burst)
{
    switch (burst->state) {
    case 0:
        if (burst->part.flags & 4) {
            burst->state = 10000;
            camisade_leap_burst_step(call, burst);
            return;
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        burst->state = 20000;
        break;
    }
    burst->timer--;
}

void camisade_leap_burst_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */

    camisade_leap_burst_step(call, call->context);
}
