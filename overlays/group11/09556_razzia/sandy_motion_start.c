#include "attack_objects.h"
#include "scene_resources.h"

extern void razzia_sandy_anim_task(EgoTaskCall *);

void razzia_sandy_anim_start(RazziaMotion *o, EgoChr *sandy)
{
    ego_task_init(&o->task, razzia_sandy_anim_task, o);
    ego_task_push_back(&g_task_tag, &o->task);

    o->character = sandy;
    o->state = 0;
}
