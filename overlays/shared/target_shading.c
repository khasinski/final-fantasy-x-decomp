#include "effect_targets.h"

/* F3 TU rank 88. */

void effect_target_set_shade_color(int idx, float r, float g, float b, int a1)
{
    Ch_SetShadeCol(effect_target_get_handle(idx), r, g, b, a1);
}
