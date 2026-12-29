#include "common.h"
#include "shared/battle/resident_api.h"
#include "families/death_magic/reaper_scale_globals.h"



s32 mega_death_target_hit_motion(s32 a0) {
    if (a0 > g_target_count - 1) {
        return 1;
    }
    if (g_target_death_flags[a0] == 0) {
        return 1;
    }
    MsDamageSetMotion(g_target_chr_ids[a0], 5, 1);
    return 1;
}
