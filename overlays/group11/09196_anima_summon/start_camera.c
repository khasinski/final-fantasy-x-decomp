#include "shared/anima_scene.h"
#include "shared/ego/task_and_control_init.h"

extern EgoTaskTag g_precam_task_tag;
extern int g_camera_state;

void anima_summon_camera_task(EgoTaskCall *);

void anima_summon_camera_start(AnimaCameraTask *camera)
{
    ego_task_init(&camera->task, anima_summon_camera_task, camera);
    ego_task_push_back(&g_precam_task_tag, &camera->task);

    {
        float zero = 0.0f;
        camera->stateTime = zero;
        camera->time = zero;
    }
    g_camera_state = 0;
}
