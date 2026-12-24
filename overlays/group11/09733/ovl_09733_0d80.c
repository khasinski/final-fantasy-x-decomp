/* 09733 spawn, fade, and wrappers (292 B, 4 funcs). */

#include "common.h"
#include "vu0.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

#include "../../types/SpawnTbl.h"

typedef struct {
    u8 pad00[0x70];
    s16 h70;
    s16 h72;
    s16 h74;
    s16 h76;
    u8 pad78[0x4C];
    float fC4;
    u8 padC8[0x08];
    Vec4 vD0;
    u8 padE0[0x24];
    void *fn104;
    u8 pad108[0x18];
    int w120;
    u16 h124;
    u8 pad126[0x0A];
} Ovl09733Ctx;

extern Ovl09733Ctx *g_scene_work;
extern SpawnTbl g_explosion_spawn_table[];
extern u8 g_ovl_mgr[];

extern int particle_mgr_start(void *, void *, int, int, float, int, int);

Ovl09733Ctx *overpass_expl2_start_entry(int idx)
{
    SpawnTbl *e = &g_explosion_spawn_table[idx];
    Ovl09733Ctx *ctx = &g_scene_work[idx];

    particle_mgr_start(g_ovl_mgr, ctx, e->w18, 0, e->f10, 0, 0);
    MMI_COPY_VEC_A3(&ctx->vD0, &e->pos);
    ctx->fC4 = e->f14;
    return ctx;
}

void overpass_expl2_fade_cb(Ovl09733Ctx *ctx)
{
    int t = --ctx->w120;

    if (t < 64) {
        if (t > 0) {
            int d = 64;
            int v = (t << 12) / d;
            ctx->h76 = v;
            ctx->h74 = v;
            ctx->h72 = v;
            ctx->h70 = v;
            return;
        }
        ctx->h124 |= 0x4000;
    }
}

void overpass_expl2_start_fade(int idx, int delay)
{
    Ovl09733Ctx *ctx = overpass_expl2_start_entry(idx);

    ctx->w120 = delay + 164;
    ctx->fn104 = (void *)overpass_expl2_fade_cb;
}

void overpass_expl2_start_default(void)
{
    overpass_expl2_start_fade(0, 0);
}
