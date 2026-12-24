#include "jecht_shot.h"

extern EgoTaskTag g_task_tag;

extern void jecht_shot_scene_task(EgoTaskCall *);

void jecht_shot_scene_start(JechtShot *w, EgoChr *actor, ScreenShake *shake)
{
    ego_task_init(&w->task, jecht_shot_scene_task, w);
    ego_task_push_back(&g_task_tag, &w->task);
    w->shake = shake;
    w->actor = actor;
    w->time = 0;
    w->state = 0;
}
