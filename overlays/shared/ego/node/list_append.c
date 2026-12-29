#include "shared/ego/ego.h"

/* F2 TU rank 118: insert an EgoListItm at the end of a task ring. Compiled with -O0. */

void EgoListTag_push_back(EgoTaskArg *msg)
{
    EgoListItm *ring = &msg->task->ring;
    EgoListItm *link = msg->link;

    link->prev = ring->prev;
    link->next = ring;
    ring->prev->next = link;
    ring->prev = link;
}
