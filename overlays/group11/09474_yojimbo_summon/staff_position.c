#include "common.h"
#include "shared/battle/resident_api.h"

extern void *effect_target_get_weapon_handle(s32, s32);

void yojimbo_summon_get_staff_tip_pos(float *out_pos)
{
    Ch_OptposGet(effect_target_get_weapon_handle(0, 0), 0xE, out_pos);
}
