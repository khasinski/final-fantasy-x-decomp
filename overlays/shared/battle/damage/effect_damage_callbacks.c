#include "shared/battle/effect_types.h"
/* Shared 09053-family helpers (TU rank 106, 169 containers): 4 tail-call wrappers. */
#include "shared/target/effect_targets.h"

void effect_apply_damage(int a, int b);

void effect_apply_damage_all_no_motion(void)
{
    effect_apply_damage(-5, 2);
}

void particle_apply_damage(P8PObj *particle)
{
    effect_apply_damage(particle->param.chr, 0);
}

void particle_apply_hit_motion_only(P8PObj *particle)
{
    effect_apply_damage(particle->param.chr, 8);
}

void particle_apply_damage_no_motion(P8PObj *particle)
{
    effect_apply_damage(particle->param.chr, 2);
}
