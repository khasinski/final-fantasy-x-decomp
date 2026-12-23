#include "common.h"

void effect_target_set_transparent(int a0, int a1, float f0);

void bahamut_summon_fade_in_opaque(void)
{
    effect_target_set_transparent(-1, 10, 1.0f);
}
