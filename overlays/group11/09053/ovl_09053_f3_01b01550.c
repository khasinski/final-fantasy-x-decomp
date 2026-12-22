#include "p7_overlay.h"

/* F3 TU rank 77. */

void effect_targets_sort_list(int arg, int a1)
{
    effect_targets_fill_damage_info(arg, &D_01B005A0, MsGetTargetSortList(arg, &D_01B005A0.count, a1));
}

int effect_target_get_chr_id(int idx)
{
    P7Targets *t = &D_01B005A0;
    int chr;

    if (idx == -1) {
        chr = t->chr;
    } else {
        chr = t->list[idx];
    }
    return chr;
}
