#include "effect_targets.h"

/* F3 TU rank 73. */

float effect_target_get_width(int idx)
{
    int chr;
    void *h;

    if (g_targets.mode == 0) {
        chr = effect_target_get_chr_id(idx);
        if (chr < 32) {
            return MsGetChrWidth(chr);
        }
    }
    h = effect_target_get_handle(idx);
    return Ch_GetThicknessBtl(h) * Ch_GetScaleZ(h);
}
