#include "p7_overlay.h"

/* F3 TU rank 152. */

void effect_target_set_rot(int idx, float dir)
{
    Ch_SetRot(effect_target_get_handle(idx), dir);
}
