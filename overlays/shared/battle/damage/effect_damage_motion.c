#include "shared/target/effect_targets.h"

/* F3 TU rank 142. */

void effect_target_set_damage_motion(int idx, int kind)
{
    MsDamageSetMotion(effect_target_get_chr_id(idx), kind, 1);
}
