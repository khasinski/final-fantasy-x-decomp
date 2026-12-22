/* Shared 09098-family tail-call helpers (76 B, 5 functions). */

typedef struct {
    unsigned char pad00[0x120];
    int w120;
} Ovl09098Ctx;

extern void effect_apply_damage(int, int);

void effect_apply_damage_all(void)
{
    effect_apply_damage(-5, 0);
}

void effect_apply_damage_all_no_motion(void)
{
    effect_apply_damage(-5, 2);
}

void particle_apply_damage(Ovl09098Ctx *ctx)
{
    effect_apply_damage(ctx->w120, 0);
}

void particle_apply_hit_motion_only(Ovl09098Ctx *ctx)
{
    effect_apply_damage(ctx->w120, 8);
}

void particle_apply_damage_no_motion(Ovl09098Ctx *ctx)
{
    effect_apply_damage(ctx->w120, 2);
}
