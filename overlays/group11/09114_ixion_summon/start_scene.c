#include "shared/ixion_summon_scene.h"
#include "shared/ego/task_and_control_init.h"

extern EgoTaskTag g_task_tag;

void ixion_summon_scene_start(IxionAction *action)
{
    ego_task_init(&action->task, ixion_summon_scene_task, action);
    ego_task_push_back(&g_task_tag, &action->task);
    action->totalFrames = 0;
    action->state = 0;
}
