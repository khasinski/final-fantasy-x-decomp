#include "ego.h"

/* F2 TU rank 67: EgoTask check / constructor. Compiled with -O0. */

extern EgoClass D_01B02790; /* EgoTask */

void EgoTaskItm_run(EgoTaskMsg *a)
{
    u32 flags;
    EgoListItm *self;

    flags = a->obj->flags;
    if (flags & 1) {
        self = &a->obj->link;
        self->klass->methods[EGO_LIST_UNLINK].unlink(&self);
        a->removed = 1;
    } else {
        a->removed = 0;
    }
}

void EgoTask_init(EgoTaskInit *a)
{
    EgoListItm *t;

    a->obj->link.klass = &D_01B02790;
    t = &a->obj->link;
    t->next = t->prev = t;
    a->obj->func = a->func;
    a->obj->context = a->context;
}
