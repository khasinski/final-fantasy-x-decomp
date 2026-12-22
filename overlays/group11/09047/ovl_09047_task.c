#include "ego.h"

/* F2 TU rank 63: task object message handlers. Compiled with -O0. */

extern EgoClass D_01B027B8; /* EgoListTag */

void func_01B0BBB0(EgoListItm *ring);

void func_01B0B9C8(EgoTaskMsg *a)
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

void func_01B0BAB0(EgoTaskTag **a)
{
    EgoTaskTag *obj;

    (*a)->klass = &D_01B027B8;
    obj = *a;
    func_01B0BBB0(&obj->ring);
}
