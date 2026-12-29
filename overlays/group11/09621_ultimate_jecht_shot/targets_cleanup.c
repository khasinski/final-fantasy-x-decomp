#include "shared/ego/character/tgts.h"

void EgoTgts_cleanup(EgoTgts **arg)
{
    EgoTgts *targets = *arg;
    EgoChr *chr = targets->chrs;
    int i;

    for (i = 0; i < targets->count; i++, chr++) {
        ego_chr_detach(chr);
        ego_chr_restore(chr);
    }
}
