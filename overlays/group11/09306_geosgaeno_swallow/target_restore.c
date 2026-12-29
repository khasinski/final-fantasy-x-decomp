#include "shared/ego/character/tgts.h"
#include "shared/ego/task_and_control_init.h"

void EgoTgts_cleanup_simple(EgoTgts **a)
{
    EgoTgts *o = *a;
    int i;

    for (i = 0; i < o->count; i++) {
        ego_chr_restore(&o->chrs[i]);
    }
}
