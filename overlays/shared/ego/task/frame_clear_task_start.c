#include "shared/ego/task_and_control_init.h"
#include "shared/ego/api.h"

extern EgoTaskTag g_task_tag;
extern EgoTask g_scene_task;
extern s16 g_scene_state;

void ego_effect_start_task_clear_frame(void)
{
    ego_task_init(&g_scene_task, ego_effect_scene_task, 0);
    ego_task_push_back(&g_task_tag, &g_scene_task);
    g_scene_state = 0;
}
