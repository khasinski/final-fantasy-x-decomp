#include "actor_controller.h"

extern EgoTaskTag g_precam_task_tag;

extern void thors_hammer_camera_task(EgoTaskCall *);

void thors_hammer_short_camera_start(SceneController *camera)
{
    ego_task_init(&camera->task, thors_hammer_camera_task, camera);
    ego_task_push_back(&g_precam_task_tag, &camera->task);
    camera->totalFrames = 0;
    camera->state = 410;
}
