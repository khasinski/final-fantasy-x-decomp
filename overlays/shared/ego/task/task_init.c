#include "shared/ego/ego.h"

/* F2 TU rank 67: EgoTask check / constructor. Compiled with -O0. */

extern EgoClass g_ego_task_class; /* EgoTask */

void EgoTaskItm_run(EgoTaskMsg *msg)
{
    u32 flags;
    EgoListItm *self;

    flags = msg->obj->flags;
    if (flags & 1) {
        self = &msg->obj->link;
        self->klass->methods[EGO_LIST_UNLINK].unlink(&self);
        msg->removed = 1;
    } else {
        msg->removed = 0;
    }
}

void EgoTask_init(EgoTaskInit *msg)
{
    EgoListItm *t;

    msg->obj->link.klass = &g_ego_task_class;
    t = &msg->obj->link;
    t->next = t->prev = t;
    msg->obj->func = msg->func;
    msg->obj->context = msg->context;
}
