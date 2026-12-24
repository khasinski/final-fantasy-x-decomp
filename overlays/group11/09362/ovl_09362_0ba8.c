#include "p8_api.h"
/* 09362 callback wrapper (40 B). */

extern void effect_target_set_transparent(int, int, float);

void quick_fade_death_dissolve_cb(void)
{
    effect_target_set_transparent(-1, 20, 0.0f);
    effect_target_bindeff_off(-1);
}
