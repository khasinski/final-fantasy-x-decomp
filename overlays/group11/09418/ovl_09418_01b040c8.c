#include "collapse_scene.h"

extern EgoTaskTag g_task_tag;

extern void geosgano_collapse_debris_task(EgoTaskCall *);

void geosgano_collapse_debris_start(CollapseDebris *debris)
{
    ego_task_init(&debris->task, geosgano_collapse_debris_task, debris);
    ego_task_push_back(&g_task_tag, &debris->task);
    debris->state = 0;
}
