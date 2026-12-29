#include "shared/target/effect_targets.h"

/* F3 TU rank 151. */

int effect_apply_damage(int a0, int a1)
{
    return MsSetDamage(g_targets.chr, a0, a1);
}
