#include "shared/ego/ego.h"

/* F2 TU rank 117: unlink an EgoListItm from its ring. Compiled with -O0. */

void EgoListItm_unlink(EgoListItm **item)
{
    EgoListItm *link = *item;
    EgoListItm *next = link->next;

    link->next->prev = link->prev;
    link->prev->next = link->next;
    link->next = link->prev = link;
}
