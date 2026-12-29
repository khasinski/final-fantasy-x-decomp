#include "shared/ego/ego.h"

/* F2 TU rank 146: EgoListItm constructor. Compiled with -O0. */

extern EgoClass g_ego_itm_class; /* EgoListItm or EgoTaskItm, depending on placement. */

void ego_itm_init(EgoListItm **item)
{
    EgoListItm *link = *item;

    link->next = link->prev = link;
    (*item)->klass = &g_ego_itm_class;
}
