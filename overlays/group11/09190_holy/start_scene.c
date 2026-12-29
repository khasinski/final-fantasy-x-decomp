#include "shared/ego/task_and_control_init.h"

typedef struct {
    EgoTask task;
    int state;
} EgoEffInit9190;

extern EgoTaskTag g_task_tag;
extern void holy_scene_task(EgoTaskCall *);

void holy_scene_start(EgoEffInit9190 *eff)
{
    ego_task_init(&eff->task, holy_scene_task, eff);
    ego_task_push_back(&g_task_tag, &eff->task);

    eff->state = 0;
}
