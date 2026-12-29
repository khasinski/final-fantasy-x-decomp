#include "effect_targets.h"

/* F3 TU rank 62. */

void effect_target_set_pos(int idx, float *pos)
{
    int chr;
    void *h;

    if (g_targets.mode == 0) {
        chr = effect_target_get_chr_id(idx);
        if (chr < 32) {
            MsSetChrPos(chr, pos);
            return;
        }
    }
    h = effect_target_get_handle(idx);
    if (Ch_GetGravMode(h) == 0) {
        Ch_SetPos3(h, pos[0], pos[1], pos[2]);
    } else {
        Ch_SetPos(h, pos[0], pos[2]);
    }
}
