#include "jecht_shot.h"

extern EgoTaskTag g_task_tag;

extern void jecht_shot_camera_task(EgoTaskCall *);

void jecht_shot_camera_start(JechtShotCamera *w, EgoChr *actor, ScreenShake *shake)
{
    ego_task_init(&w->task, jecht_shot_camera_task, w);
    ego_task_push_back(&g_task_tag, &w->task);
    w->shake = shake;
    w->actor = actor;
    w->state = 0;
}
