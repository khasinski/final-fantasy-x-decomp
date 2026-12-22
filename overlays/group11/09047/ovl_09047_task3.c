#include "ego.h"

/* F2 TU rank 107: EgoTaskTag constructor. Compiled with -O0. */

extern EgoClass D_01B027D8; /* EgoTaskTag */

void func_01B0BE28(EgoListItm *ring);

void EgoTaskTag_init(EgoTaskTag **a)
{
    EgoTaskTag *task;
    EgoTaskTag *self;

    (*a)->klass = &D_01B027D8;
    task = *a;
    self = *a;
    func_01B0BE28(&self->ring);
    func_01B0BE28(&task->ring);
    task->flags = 1;
}
