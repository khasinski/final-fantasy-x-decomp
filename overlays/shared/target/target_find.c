#include "effect_targets.h"

/* F3 TU rank 78: index of a chr id in the target list (0 if absent). */

int effect_targets_find_chr_index(int chr)
{
    int n = g_targets.count;
    int found = 0;
    int i;

    for (i = 0; i < n; i++) {
        if (chr == effect_target_get_chr_id(i)) {
            found = i;
            break;
        }
    }
    return found;
}
