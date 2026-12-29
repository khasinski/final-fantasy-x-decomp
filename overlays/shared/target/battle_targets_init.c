#include "effect_targets.h"

/* F3 TU rank 45: target set setup. */

void effect_targets_init_battle(int effectId)
{
    int chr;

#ifndef FFX_EFFECT_JP
    g_targets.arg = effectId;
#endif
    g_targets.mode = 0;
    chr = MsGetEff2Chr(effectId);
    g_targets.chr = chr;
    g_targets.handle = effect_chr_get_handle(chr);
    effect_targets_fill_damage_info(effectId, &g_targets, MsGetTargetList(effectId, &g_targets.count));
}
