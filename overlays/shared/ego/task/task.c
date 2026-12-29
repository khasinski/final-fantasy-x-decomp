#include "shared/ego/ego.h"

/* F2 TU rank 63: task object message handlers. Compiled with -O0. */

extern EgoClass g_ego_list_tag_class; /* EgoListTag */

void ego_list_itm_init(EgoListItm *ring);

void EgoTask_run(EgoTaskMsg *a)
{
    EgoTaskCall call;
    u32 flags;
    EgoListItm *self;

    flags = a->obj->flags;
    if (flags & 1) {
        self = &a->obj->link;
        self->klass->methods[EGO_LIST_UNLINK].unlink(&self);
        a->removed = 1;
    } else {
        a->removed = 0;
        if (a->removed & 1) {
            return;
        }
        call.task = a->obj;
        call.context = a->obj->context;
        a->obj->func(&call);
    }
}

void EgoListTag_init(EgoTaskTag **a)
{
    EgoTaskTag *obj;

    (*a)->klass = &g_ego_list_tag_class;
    obj = *a;
    ego_list_itm_init(&obj->ring);
}
