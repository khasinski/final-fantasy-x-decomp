/* Shared 09513-family sound/effect trigger wrapper (20 B). */

#include "../../types/Ovl09513Ctx.h"

extern void effect_target_get_bone_pos(int, int, int, void *);

void boss_attach_bone153_cb(Ovl09513Ctx *ctx)
{
    effect_target_get_bone_pos(-1, 153, 0, &ctx->fD0);
}
