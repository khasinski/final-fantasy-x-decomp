#include "p7_overlay.h"

/* F3 TU rank 79: loops over all targets calling a (idx, val) helper
 * (effect_target_set_visible in 223 containers; effect_target_set_weight in 9435/9492). */

void func_01B024B0(int idx, int val);

void effect_targets_set_visible(int visible)
{
    int i;

    for (i = 0; i < D_01B005A0.count; i++) {
        func_01B024B0(i, visible);
    }
}
