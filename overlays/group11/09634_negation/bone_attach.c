/* 09634 trigger callback helper (20 B). */

#include "shared/battle/effect_types.h"

extern void effect_target_get_bone_pos(int, int, int, void *);

void boss_attach_bone151_cb(P8PObj *ctx)
{
    effect_target_get_bone_pos(-1, 151, 0, &ctx->trans);
}
