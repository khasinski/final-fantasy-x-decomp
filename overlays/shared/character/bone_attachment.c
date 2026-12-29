/* Shared 09513-family sound/effect trigger wrapper (20 B). */

#include "shared/battle/effect_types.h"

extern void effect_target_get_bone_pos(int, int, int, void *);

void boss_attach_bone153_cb(P8PObj *particle)
{
    effect_target_get_bone_pos(-1, 153, 0, &particle->trans);
}
