#include "scene.h"

extern EgoTaskTag g_task_tag;

void anima_summon_event_scene_start(AnimaScene *w)
{
    ego_task_init(&w->task, anima_summon_event_scene_task, w);
    ego_task_push_back(&g_task_tag, &w->task);
    w->state = 0;
    w->time = w->timer = 0.0f;
}
