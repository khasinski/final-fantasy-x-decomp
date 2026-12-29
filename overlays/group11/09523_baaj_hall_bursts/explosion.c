#include "shared/script/effect_script.h"
#include "shared/battle/effect_types.h"
/* 09523 spawn & stop helpers (172 B span / 168 B code, 2 funcs). */

extern P8PppMgr g_ovl_mgr;
extern P8PObj g_explosion_particles[];

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern int particle_mgr_free(P8PppMgr *, P8PObj *);

void baaj_door_expl_start_cb(EffectScript *script)
{
    P8PObj *ctx = &g_explosion_particles[script->reg[0].number];

    particle_mgr_start(&g_ovl_mgr, ctx, 0, 0.03f, 0, 0, 0);
    ctx->trans.v.z = -190.0f;
    ctx->rot.v.y = 3.1415927f;
    ctx->trans.v.y = 0.0f;
    ctx->trans.v.x = 0.0f;
}

void baaj_door_expl_stop_cb(EffectScript *script)
{
    particle_mgr_free(&g_ovl_mgr, &g_explosion_particles[script->reg[0].number]);
}
