#include "scene_state.h"
#include "shared/ego/task_and_control_init.h"

extern void double_reaper_hit_burst_task(EgoTaskCall *);

void double_reaper_hit_burst_start(SceneTask09317 *a0, void *a1, s32 a2)
{
    ego_task_init(&a0->task, double_reaper_hit_burst_task, a0);
    ego_task_push_back(&g_task_tag, &a0->task);

    a0->w30 = a2;
    a0->p34 = a1;
    a0->state18 = 0;
}
