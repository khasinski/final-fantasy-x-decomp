#include "shared/ego/ego.h"

/* F2 TU rank 107: EgoTaskTag constructor. Compiled with -O0. */

extern EgoClass g_ego_task_tag_class; /* EgoTaskTag */

void ego_list_itm_init(EgoListItm *ring);

void EgoTaskTag_init(EgoTaskTag **a)
{
    EgoTaskTag *task;
    EgoTaskTag *self;

    (*a)->klass = &g_ego_task_tag_class;
    task = *a;
    self = *a;
    ego_list_itm_init(&self->ring);
    ego_list_itm_init(&task->ring);
#ifndef FFX_EFFECT_JP_060
    task->flags = 1;
#endif
}
