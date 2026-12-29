/* Shared 09053-family helper (TU rank 390, 169 containers): tail-call wrapper. */
#include "shared/target/effect_targets.h"

struct P8PObj;
void effect_apply_damage(int a, int b);

void effect_apply_damage_all(struct P8PObj *obj)
{
    (void)obj;
    effect_apply_damage(-5, 0);
}
