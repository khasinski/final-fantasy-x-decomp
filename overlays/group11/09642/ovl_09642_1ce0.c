#include "common.h"

struct Chr;
extern int Ch_SetHideEffect(struct Chr *, int);
extern struct Chr *effect_target_get_weapon_handle(int, int);

void func_01B01CE0(void)
{
    struct Chr *p = effect_target_get_weapon_handle(0, 1);
    if (p != 0) {
        Ch_SetHideEffect(p, 1);
    }
}
