#include "common.h"
#include "ovl_resident.h"

extern void *effect_target_get_weapon_handle(s32, s32);

void func_01B022D8(float *a0)
{
    Ch_OptposGet(effect_target_get_weapon_handle(0, 0), 0xE, a0);
}
