#include "anima_summon.h"

extern EgoTaskTag g_task_tag;

extern void unused_anima_summon_scene_task(EgoTaskCall *);

void unused_anima_summon_scene_start(AnimaScene *scene)
{
    ego_task_init(&scene->task, unused_anima_summon_scene_task, scene);
    ego_task_push_back(&g_task_tag, &scene->task);
    scene->state = 0;
    scene->time = scene->phaseTime = 0.0f;
}
