#include "ixion_summon_scene.h"
#include "shared/ego/task_and_control_init.h"

extern EgoTaskTag g_precam_task_tag;

void ixion_summon_camera_start(IxionCamera *camera)
{
    ego_task_init(&camera->task, ixion_summon_camera_task, camera);
    ego_task_push_back(&g_precam_task_tag, &camera->task);
    camera->totalFrames = 0;
    camera->state = 150;
}
