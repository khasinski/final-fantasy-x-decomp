#include "ixion_scene.h"

extern EgoTaskTag g_precam_task_tag;
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void ixion_summon_camera_start(IxionCamera *camera)
{
    union { EgoTaskInit init; EgoTaskArg queue; } message;

    message.init.obj = &camera->task;
    message.init.context = camera;
    message.init.func = ixion_summon_camera_task;
    EgoTask_init(&message.init);
    message.queue.link = &camera->task.link;
    message.queue.task = &g_precam_task_tag;
    EgoTaskTag_push_back(&message.queue);
    camera->totalFrames = 0;
    camera->state = 150;
}
