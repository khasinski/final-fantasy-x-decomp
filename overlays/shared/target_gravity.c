#include "effect_targets.h"

/* F3 TU rank 141. */

int effect_target_set_gravity(int idx, int a1)
{
    return MsSetChrGravity(effect_target_get_chr_id(idx), a1);
}
