#include "ego.h"

/* F2 TU rank 146: EgoListItm constructor. Compiled with -O0. */

extern EgoClass D_01B02748; /* EgoListItm or EgoTaskItm, depending on placement. */

void func_01B0B628(EgoListItm **a)
{
    EgoListItm *link = *a;

    link->next = link->prev = link;
    (*a)->klass = &D_01B02748;
}
