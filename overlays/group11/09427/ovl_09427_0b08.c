#include "p8_types.h"
/* 09427 spawn helper (104 B). */

extern u8 g_ovl_mgr[];
extern P8PObj g_ice_crack_particle;

extern void particle_mgr_start(void *, void *, int, int, int, int, float);

void ice_crack_start_cb(void)
{
    P8PObj *ctx = &g_ice_crack_particle;

    particle_mgr_start(g_ovl_mgr, ctx, 0, 0, 0, 0, 1.0f);
    ctx->trans.v.w = 1.0f;
    ctx->trans.v.y = 0.0f;
    ctx->trans.v.z = 0.0f;
    ctx->trans.v.x = 0.0f;
}
