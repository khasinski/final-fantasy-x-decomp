/* 09047 starts a group effect by enqueuing its embedded EgoTask. */
#include "p6_character_group.h"
#include "externs.h"

extern void ego_group_effect_task(EgoTaskCall *);
extern void EgoTask_init(EgoTaskInit *);
extern void EgoTaskTag_push_back(EgoTaskArg *);

void ego_group_effect_start(EgoGroupEffect *eff)
{
    union {
        EgoTaskInit init;
        EgoTaskArg enqueue;
    } msg;

    msg.init.obj = &eff->task;
    msg.init.func = ego_group_effect_task;
    msg.init.context = eff;
    EgoTask_init(&msg.init);

    msg.enqueue.task = &g_task_tag;
    msg.enqueue.link = &eff->task.link;
    EgoTaskTag_push_back(&msg.enqueue);

    eff->state = 0;
    eff->elapsed = eff->elapsed20 = 0.0f;
}
