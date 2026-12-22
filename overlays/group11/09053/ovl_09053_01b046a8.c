/* Shared 09053-family helper (TU rank 390, 169 containers): tail-call wrapper. */
#include "p7_overlay.h"

void effect_apply_damage(int a, int b);

void effect_apply_damage_all(void)
{
    effect_apply_damage(-5, 0);
}
