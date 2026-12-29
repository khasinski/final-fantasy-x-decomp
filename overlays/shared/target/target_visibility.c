#include "effect_targets.h"

/* F3 TU rank 79: loops over all targets calling a (idx, val) helper
 * (effect_target_set_visible in 223 containers; effect_target_set_weight in 9435/9492). */

void effect_target_set_visible(int idx, int val);

void effect_targets_set_visible(int visible)
{
    int i;

    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_visible(i, visible);
    }
}
