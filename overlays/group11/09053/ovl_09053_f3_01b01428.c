#include "p7_overlay.h"

/* F3 TU rank 45: target set setup. */

void effect_targets_init_battle(int arg)
{
    int chr;

    D_01B005A0.arg = arg;
    D_01B005A0.mode = 0;
    chr = MsGetEff2Chr(arg);
    D_01B005A0.chr = chr;
    D_01B005A0.handle = effect_chr_get_handle(chr);
    effect_targets_fill_damage_info(arg, &D_01B005A0, MsGetTargetList(arg, &D_01B005A0.count));
}
