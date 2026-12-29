/* Shared 09053-family helper (TU rank 36, 215 containers): init target handles. */
#include "effect_targets.h"

void effect_targets_init_field(int effectId)
{
    P7Targets *t = &g_targets;
    int i;

#ifndef FFX_EFFECT_JP
    t->arg = effectId;
#endif
    t->mode = 1;
    t->handle = effect_chr_get_handle(t->chr);
    for (i = 0; i < t->count; i++) {
        u8 chr = t->ids[i];

        t->handles[chr] = (sptr)effect_chr_get_handle(chr);
    }
    t->list = t->ids;
}
