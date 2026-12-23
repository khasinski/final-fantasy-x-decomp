#include "jecht_shot.h"

extern EgoTaskTag D_01B00B80;

extern void jecht_shot_camera_task(EgoTaskCall *);

void jecht_shot_camera_start(JechtShotCamera *w, EgoChr *actor, ScreenShake *shake)
{
    ego_task_init(&w->task, jecht_shot_camera_task, w);
    ego_task_push_back(&D_01B00B80, &w->task);
    w->shake = shake;
    w->actor = actor;
    w->state = 0;
}
