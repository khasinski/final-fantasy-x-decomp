#include "anima_summon.h"

extern EgoTaskTag g_precam_task_tag;
extern s32 g_camera_state;

extern void unused_anima_summon_camera_task(EgoTaskCall *);

void unused_anima_summon_camera_start(AnimaCamera *camera)
{
    ego_task_init(&camera->task, unused_anima_summon_camera_task, camera);
    ego_task_push_back(&g_precam_task_tag, &camera->task);
    camera->time = camera->phaseTime = 0.0f;
    g_camera_state = 60;
}
