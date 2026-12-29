#include "shared/ego_tgts.h"
#include "shared/ego_init.h"

void EgoTgts_cleanup_simple(EgoTgts **a)
{
    EgoTgts *o = *a;
    int i;

    for (i = 0; i < o->count; i++) {
        ego_chr_restore(&o->chrs[i]);
    }
}
