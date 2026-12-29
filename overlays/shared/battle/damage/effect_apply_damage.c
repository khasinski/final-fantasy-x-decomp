#include "shared/target/effect_targets.h"

/* F3 TU rank 151. */

int effect_apply_damage(int targetSelector, int flags)
{
    return MsSetDamage(g_targets.chr, targetSelector, flags);
}
