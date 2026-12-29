#include "shared/battle/effect_api.h"
/* 09241 tail-call helper (12 B). */


void reappear_show_caster_cb(void)
{
    effect_target_set_visible(-1, 1);
}
