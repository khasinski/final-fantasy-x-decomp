#include "shared/ego/task_and_control_init.h"

/* Task of the camera; see dark_anima_summon_camera_task. */
typedef struct {
    EgoTask task;
    float elapsed;              /* 0x18 seconds */
    float phaseTime;            /* 0x1C seconds since the last change of g_camera_state */
} SummonCamera;

extern EgoTaskTag g_precam_task_tag;
extern int g_camera_state;
extern void dark_anima_summon_camera_task(EgoTaskCall *);

void dark_anima_summon_camera_start(SummonCamera *camera)
{
    ego_task_init(&camera->task, dark_anima_summon_camera_task, camera);
    ego_task_push_back(&g_precam_task_tag, &camera->task);
    camera->elapsed = camera->phaseTime = 0.0f;
    g_camera_state = 0;
}
