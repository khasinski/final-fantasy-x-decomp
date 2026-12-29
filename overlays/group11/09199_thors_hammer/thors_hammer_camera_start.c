#include "shared/ego/camera/camera_scene.h"
#include "shared/ego/task_and_control_init.h"

extern void g_fn_cb(EgoTaskCall *);
extern EgoTaskTag g_precam_task_tag;

void thors_hammer_camera_start(IxionCamera *camera)
{
    ego_task_init(&camera->task, g_fn_cb, camera);
    ego_task_push_back(&g_precam_task_tag, &camera->task);
    camera->updateCount = 0;
    camera->state = 0x64;
}
