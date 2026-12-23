#include "common.h"

extern int Ch_SetHideEffect(int, int);
extern int effect_target_get_weapon_handle(int, int);

void summon_hide_yuna_weapon(void)
{
    int p = effect_target_get_weapon_handle(0, 1);
    if (p != 0) {
        Ch_SetHideEffect(p, 1);
    }
}
