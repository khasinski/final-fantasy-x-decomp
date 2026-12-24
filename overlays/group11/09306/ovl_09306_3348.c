#include "ego_tgts.h"

void EgoTgts_cleanup_simple(EgoTgts **a)
{
    EgoTgts *o = *a;
    int i;
    EgoChr *ptr;

    for (i = 0; i < o->count; i++) {
        ptr = &o->chrs[i];
        EgoChr_restore_thunk(&ptr);
    }
}
