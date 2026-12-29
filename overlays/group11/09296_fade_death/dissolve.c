#include "shared/battle/effect_api.h"
/* 09296 callback helper (40 B). */


void fade_death_dissolve_cb(void)
{
    effect_target_set_transparent(-1, 0.0f, 40);
    effect_target_bindeff_off(-1);
}
