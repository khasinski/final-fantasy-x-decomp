#include "common.h"
#include "shared/battle/effect_api.h"
#include "shared/battle/resident_api.h"

struct Chr;

void summon_hide_yuna_weapon(void)
{
    struct Chr *p = effect_target_get_weapon_handle(0, 1);
    if (p != 0) {
        Ch_SetHideEffect(p, 1);
    }
}
