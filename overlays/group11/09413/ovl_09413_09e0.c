#include "p8_types.h"
/* 09413 spawn helper (128 B). */

extern u8 g_ovl_mgr[];
extern P8PObj g_ovl_ctx;

extern void particle_mgr_start(void *, void *, int, int, float, int, int);
extern void fn_ovl_0e20(int, void *, int);
extern float fn_ovl_0cf8(int);

void ovl_09413_09e0(void)
{
    P8PObj *ctx = &g_ovl_ctx;

    particle_mgr_start(g_ovl_mgr, ctx, 0, 0, 0.9f, 0, 0);
    fn_ovl_0e20(-1, &ctx->trans.v.x, 3);
    ctx->trans.v.y -= 0.5f;
    ctx->rot.v.y = fn_ovl_0cf8(-1);
}
