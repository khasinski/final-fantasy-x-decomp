#include "shared/ego/ego.h"

/* F2 TU rank 146: EgoListItm constructor. Compiled with -O0. */

extern EgoClass g_ego_itm_class; /* EgoListItm or EgoTaskItm, depending on placement. */

void ego_itm_init(EgoListItm **a)
{
    EgoListItm *link = *a;

    link->next = link->prev = link;
    (*a)->klass = &g_ego_itm_class;
}
