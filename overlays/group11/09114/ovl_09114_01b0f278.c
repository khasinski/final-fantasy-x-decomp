#include "ixion_scene.h"

extern EgoTaskTag D_01B00F58;
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void ixion_summon_scene_start(IxionAction *action)
{
    union { EgoTaskInit init; EgoTaskArg queue; } message;

    message.init.obj = &action->task;
    message.init.func = ixion_summon_scene_task;
    message.init.context = action;
    EgoTask_init(&message.init);
    message.queue.task = &D_01B00F58;
    message.queue.link = &action->task.link;
    EgoTaskTag_push_back(&message.queue);
    action->totalFrames = 0;
    action->state = 0;
}
