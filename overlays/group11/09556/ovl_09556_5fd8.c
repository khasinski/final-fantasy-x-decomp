#include "razzia.h"
#include "externs.h"

extern void razzia_scene_task(EgoTaskCall *);

void razzia_scene_start(RazziaScene *o)
{
    ego_task_init(&o->task, razzia_scene_task, o);
    ego_task_push_back(&D_01B008D0, &o->task);

    o->frame = 0;
    o->state = 0;
}
