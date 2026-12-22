#include "p7_overlay.h"

/* F3 TU rank 197. */

void effect_target_cloth_reset(int idx)
{
    Ch_ClothReset2(effect_target_get_handle(idx));
}
