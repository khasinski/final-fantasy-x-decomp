#include "effect_targets.h"

/* F3 TU rank 45: target set setup. */

void effect_targets_init_battle(int arg)
{
    int chr;

#ifndef FFX_EFFECT_JP
    g_targets.arg = arg;
#endif
    g_targets.mode = 0;
    chr = MsGetEff2Chr(arg);
    g_targets.chr = chr;
    g_targets.handle = effect_chr_get_handle(chr);
    effect_targets_fill_damage_info(arg, &g_targets, MsGetTargetList(arg, &g_targets.count));
}
