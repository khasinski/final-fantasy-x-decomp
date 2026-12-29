#include "shared/battle/effect_api.h"
/* Shared 09285-family target position getter (36 B, 5 containers). */

extern int g_ovl_tbl[];

void effect_get_caster_bone_pos_indexed(int idx, void *dst)
{
    effect_target_get_bone_pos(-1, g_ovl_tbl[idx], 0, dst);
}
