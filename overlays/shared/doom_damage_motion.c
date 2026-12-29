#include "common.h"

#include "shared/battle/resident_api.h"
extern int g_effect_id;
extern int g_doom_inflicted;
extern int g_target_id;

int doom_damage_motion_init(void)
{
    if (g_doom_inflicted != 0) {
        MsDamageSetMotion(g_target_id, 5, 1);
    }
    return 1;
}

int doom_miss_damage_update(void)
{
    if (g_doom_inflicted == 0) {
        MsSetDamage(g_effect_id, g_target_id, 0);
        return 1;
    }
}
