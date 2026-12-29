#include "group11/09199_thors_hammer/thors_hammer_short_scene_work.h"

extern void thors_hammer_short_hits_task(EgoTaskCall *);

void thors_hammer_short_hits_start(ShortHits *work, TargetGroup *targets)
{
    ego_task_init(&work->task, thors_hammer_short_hits_task, work);
    ego_task_push_back(&g_task_tag, &work->task);
    targets->flags |= 2;
    work->targets = targets;
    work->stateFrames = 0;
    work->state = 0;
}
