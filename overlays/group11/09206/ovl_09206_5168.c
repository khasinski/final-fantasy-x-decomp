#include "common.h"
#include "p8_api.h"
#include "ovl_resident.h"

struct Chr;

void summon_hide_yuna_weapon(void)
{
    struct Chr *p = effect_target_get_weapon_handle(0, 1);
    if (p != 0) {
        Ch_SetHideEffect(p, 1);
    }
}
