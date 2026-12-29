#include "shared/battle/effect_api.h"
/* 09362 callback wrapper (40 B). */


void quick_fade_death_dissolve_cb(void)
{
    effect_target_set_transparent(-1, 0.0f, 20);
    effect_target_bindeff_off(-1);
}
