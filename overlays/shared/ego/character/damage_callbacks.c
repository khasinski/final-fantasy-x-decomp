/* Shared 09098-family tail-call helpers (76 B, 5 functions). */

#include "shared/battle/effect_types.h"

extern void effect_apply_damage(int, int);

void effect_apply_damage_all(P8PObj *obj)
{
    (void)obj;
    effect_apply_damage(-5, 0);
}

void effect_apply_damage_all_no_motion(void)
{
    effect_apply_damage(-5, 2);
}

void particle_apply_damage(P8PObj *ctx)
{
    effect_apply_damage(ctx->param.chr, 0);
}

void particle_apply_hit_motion_only(P8PObj *ctx)
{
    effect_apply_damage(ctx->param.chr, 8);
}

void particle_apply_damage_no_motion(P8PObj *ctx)
{
    effect_apply_damage(ctx->param.chr, 2);
}
