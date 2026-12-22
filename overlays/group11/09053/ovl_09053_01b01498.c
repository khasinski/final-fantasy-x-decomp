/* Shared 09053-family helper (TU rank 36, 215 containers): init target handles. */
#include "p7_overlay.h"

void effect_targets_init_field(int arg)
{
    P7Targets *t = &D_01B005A0;
    int i;
    int chr;

    t->arg = arg;
    t->mode = 1;
    t->handle = effect_chr_get_handle(t->chr);
    for (i = 0; i < t->count; i++) {
        sptr *handles;

        chr = t->ids[i];
        handles = (sptr *)t->handles;
        /* DEBT(CAST): integer store aliases t->count and the unsigned add matches addu s0,s3,s0. */
        *(sptr *)((uptr)handles + (uptr)(chr << (sizeof(*handles) == 8 ? 3 : 2))) = (sptr)effect_chr_get_handle(chr);
    }
    t->list = t->ids;
}
