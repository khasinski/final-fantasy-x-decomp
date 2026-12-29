#include "effect_targets.h"

/* F3 TU rank 175. */

float effect_target_get_ground_y(int idx)
{
    return Ch_GetJimen(effect_target_get_handle(idx));
}
