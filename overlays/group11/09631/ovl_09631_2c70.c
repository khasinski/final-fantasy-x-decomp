#include "common.h"

void effect_target_set_transparent(int idx, int frames, float alpha);

void bahamut_summon_fade_in_opaque(void)
{
    effect_target_set_transparent(-1, 10, 1.0f);
}
