#include "shared/ego/camera/camera_scene.h"
#include "shared/ego/task_and_control_init.h"

extern void g_fn_cb(EgoTaskCall *);
extern EgoTaskTag g_task_tag;

void ego_task_start_with_arg(IxionActor *actor, void *subject)
{
    ego_task_init(&actor->task, g_fn_cb, actor);
    ego_task_push_back(&g_task_tag, &actor->task);
    actor->subject = subject;
    actor->stateFrames = 0;
    actor->state = 0;
}
