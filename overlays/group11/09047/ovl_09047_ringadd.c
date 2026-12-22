#include "ego.h"

/* F2 TU rank 118: insert an EgoListItm at the end of a task ring. Compiled with -O0. */

void func_01B0BB38(EgoTaskArg *a)
{
    EgoListItm *ring = &a->task->ring;
    EgoListItm *link = a->link;

    link->prev = ring->prev;
    link->next = ring;
    ring->prev->next = link;
    ring->prev = link;
}
