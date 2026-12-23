/* 09634 trigger callback helper (20 B). */

#include "../../types/Ovl09513Ctx.h"

extern void effect_target_get_bone_pos(int, int, int, void *);

void boss_attach_bone151_cb(Ovl09513Ctx *ctx)
{
    effect_target_get_bone_pos(-1, 151, 0, &ctx->fD0);
}
