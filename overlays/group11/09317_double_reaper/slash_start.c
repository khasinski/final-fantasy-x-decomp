#include "scene_task.h"
#include "shared/ego/task_and_control_init.h"

extern void double_reaper_slash_task(EgoTaskCall *);

void double_reaper_slash_start(SceneTask09317 *task, void *targets, s32 targetCount)
{
    ego_task_init(&task->task, double_reaper_slash_task, task);
    ego_task_push_back(&g_task_tag, &task->task);

    task->targetCount = targetCount;
    task->targets = targets;
    task->state = 0;
}
