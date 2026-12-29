/* 09733 spawn, fade, and wrappers (292 B, 4 funcs). */

#include "shared/particle/particle_spawn.h"
#include "vu0.h"

extern ParticleSpawnScene3 *g_scene_work;
extern P8PppMgr g_ovl_mgr;
extern ParticleSpawn g_explosion_spawn_table[];

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, int);

P8PObj *overpass_expl2_start_entry(int idx)
{
    ParticleSpawn *e = &g_explosion_spawn_table[idx];
    P8PObj *ctx = &g_scene_work->particles[idx];

    particle_mgr_start(&g_ovl_mgr, ctx, e->resource, e->speed, 0, 0, 0);
    MMI_COPY_VEC_A3(&ctx->trans, &e->position);
    ctx->rot.v.y = e->yaw;
    return ctx;
}

void overpass_expl2_fade_cb(P8PObj *ctx)
{
    int t = --ctx->param.countdown;

    if (t < 64) {
        if (t > 0) {
            int d = 64;
            int v = (t << 12) / d;
            ctx->channels[3] = v;
            ctx->channels[2] = v;
            ctx->channels[1] = v;
            ctx->channels[0] = v;
            return;
        }
        ctx->flags |= 0x4000;
    }
}

void overpass_expl2_start_fade(int idx, int delay)
{
    P8PObj *ctx = overpass_expl2_start_entry(idx);

    ctx->param.countdown = delay + 164;
    ctx->on_tick = overpass_expl2_fade_cb;
}

void overpass_expl2_start_default(void)
{
    overpass_expl2_start_fade(0, 0);
}
