#include "p8_types.h"
/* 09358 trigger callback helper (36 B). */

extern P8Vec g_ovl_tbl[];
extern void effect_target_get_bone_pos(int, int, void *, void *);

void convergence_attach_bone11_cb(P8PObj *ctx)
{
    effect_target_get_bone_pos(-1, 11, &g_ovl_tbl[ctx->param.chr], ctx->trans.f);
}
