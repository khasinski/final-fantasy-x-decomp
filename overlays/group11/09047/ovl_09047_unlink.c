#include "ego.h"

/* F2 TU rank 117: unlink an EgoListItm from its ring. Compiled with -O0. */

void func_01B0B6A8(EgoListItm **a)
{
    EgoListItm *link = *a;
    EgoListItm *next = link->next;

    link->next->prev = link->prev;
    link->prev->next = link->next;
    link->next = link->prev = link;
}
