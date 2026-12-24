#include "jecht_shot.h"

extern EgoTaskTag g_task_tag;

extern void jecht_shot_caster_motion_task(EgoTaskCall *);

void jecht_shot_caster_motion_start(CasterMotion *w, EgoChr *actor, EgoStdMat *frame)
{
    EgoFloat4 unused; /* DEBT(PADDING): retail has 16 unused bytes of stack here */

    ego_task_init(&w->task, jecht_shot_caster_motion_task, w);
    ego_task_push_back(&g_task_tag, &w->task);
    w->frame = frame;
    w->actor = actor;
    w->angle = 0;
    w->state = 0;
}
