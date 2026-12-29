#include "shared/ego/ego.h"

/* F2 TU rank 63: task object message handlers. Compiled with -O0. */

extern EgoClass g_ego_list_tag_class; /* EgoListTag */

void ego_list_itm_init(EgoListItm *ring);

void EgoTask_run(EgoTaskMsg *msg)
{
    EgoTaskCall call;
    u32 flags;
    EgoListItm *self;

    flags = msg->obj->flags;
    if (flags & 1) {
        self = &msg->obj->link;
        self->klass->methods[EGO_LIST_UNLINK].unlink(&self);
        msg->removed = 1;
    } else {
        msg->removed = 0;
        if (msg->removed & 1) {
            return;
        }
        call.task = msg->obj;
        call.context = msg->obj->context;
        msg->obj->func(&call);
    }
}

void EgoListTag_init(EgoTaskTag **msg)
{
    EgoTaskTag *obj;

    (*msg)->klass = &g_ego_list_tag_class;
    obj = *msg;
    ego_list_itm_init(&obj->ring);
}
