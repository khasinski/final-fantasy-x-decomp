#include "shared/battle/resident_api.h"
extern int g_effect_id;
extern int g_target_id;
int effect_apply_stored_damage(void) {
    MsSetDamage(g_effect_id, g_target_id, 0);
    return 1;
}
