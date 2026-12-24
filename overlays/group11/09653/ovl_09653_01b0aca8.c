#include "thors_hammer.h"

extern void thors_hammer_short_hits_task(EgoTaskCall *);

void thors_hammer_short_hits_start(ShortHits *w, TargetGroup *targets)
{
    ego_task_init(&w->task, thors_hammer_short_hits_task, w);
    ego_task_push_back(&g_task_tag, &w->task);
    targets->flags |= 2;
    w->targets = targets;
    w->stateFrames = 0;
    w->state = 0;
}
