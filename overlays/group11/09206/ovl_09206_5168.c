#include "common.h"

extern int Ch_SetHideEffect(int, int);
extern int effect_target_get_weapon_handle(int, int);

void func_01B01CE0(void)
{
    int p = effect_target_get_weapon_handle(0, 1);
    if (p != 0) {
        Ch_SetHideEffect(p, 1);
    }
}
