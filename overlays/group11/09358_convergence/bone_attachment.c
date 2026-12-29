#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"
/* 09358 trigger callback helper (36 B). */

extern P8Vec g_ovl_tbl[];

void convergence_attach_bone11_cb(P8PObj *ctx)
{
    effect_target_get_bone_pos(-1, 11, &g_ovl_tbl[ctx->param.chr], ctx->trans.f);
}
