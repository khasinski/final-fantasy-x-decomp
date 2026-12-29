#include "shared/battle/effect_types.h"
/* 09682 spawn helper & wrapper (144 B, 2 funcs). */

#include "shared/script/effect_script.h"
#include "shared/particle/particle_spawn.h"
#include "vu0.h"

extern ParticleSpawnScene *g_scene_work;
extern ParticleSpawn g_particle_spawn_table[];
extern P8PppMgr g_ovl_mgr;

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, int);

P8PObj *znkd_shatter_start_entry(int idx)
{
    ParticleSpawn *e = &g_particle_spawn_table[idx];
    P8PObj *ctx = &g_scene_work->particles[idx];
    P8Vec *dst;

    particle_mgr_start(&g_ovl_mgr, ctx, e->resource, e->speed, 0, 0, 0);
    dst = &ctx->trans;
    MMI_COPY_VEC_A3(dst, &e->position);
    ctx->rot.v.y = e->yaw;
    return ctx;
}

void znkd_shatter_start_cb(EffectScript *script)
{
    znkd_shatter_start_entry(script->reg[0].number);
}
