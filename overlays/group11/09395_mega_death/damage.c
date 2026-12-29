#include "common.h"
#include "shared/battle/resident_api.h"

extern int g_no_target_dies;
extern int g_flash_frames;
extern int g_target_count;
extern int g_target_death_flags[];
extern u8 *g_target_chr_ids;
extern int g_effect_id;

int mega_death_apply_all_damage(void)
{
    int i;

    if (g_no_target_dies != 0) {
        return 0;
    }
    if (g_flash_frames < 0x28) {
        return 1;
    }
    for (i = 0; i < 3 && i <= g_target_count - 1; i++) {
        if (g_target_death_flags[i] != 0) {
            MsSetDamage(g_effect_id, g_target_chr_ids[i], 0);
        }
    }
    return 0;
}
