#include "effect_targets.h"

/* F3 TU rank 85. */

float effect_target_get_height_scale(int idx)
{
    float f = effect_target_get_height(idx) / 17.0f;

    if (f < 1.0f) {
        f = 1.0f;
    }
    if (f > 3.0f) {
        f = 3.0f;
    }
    return f;
}
