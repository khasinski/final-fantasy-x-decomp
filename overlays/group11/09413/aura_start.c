#include "shared/battle/effect_types.h"
/* 09413 spawn helper (128 B). */

extern u8 g_ovl_mgr[];
extern P8PObj g_caster_particle;

extern void particle_mgr_start(void *, void *, int, float, int, int, int);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);

void field_aura_start_cb(void)
{
    P8PObj *ctx = &g_caster_particle;

    particle_mgr_start(g_ovl_mgr, ctx, 0, 0.9f, 0, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 3);
    ctx->trans.v.y -= 0.5f;
    ctx->rot.v.y = effect_target_get_yaw(-1);
}
