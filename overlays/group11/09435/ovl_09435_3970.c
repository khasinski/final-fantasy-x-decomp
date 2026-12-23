#include "motion.h"

extern void effect_target_set_visible(int, int);

void slice_dice_set_targets_visible(int visible)
{
    int i;

    for (i = 0; i < D_01B00718.count; i++) {
        effect_target_set_visible(i, visible);
    }
}
