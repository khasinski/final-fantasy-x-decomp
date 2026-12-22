/* 09634 trigger callback helper (20 B). */

#include "../../types/Ovl09513Ctx.h"

extern void effect_target_get_bone_pos(int, int, int, void *);

void ovl_09634_0c20(Ovl09513Ctx *ctx)
{
    effect_target_get_bone_pos(-1, 151, 0, &ctx->fD0);
}
