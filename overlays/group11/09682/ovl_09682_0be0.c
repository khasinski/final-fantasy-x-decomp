#include "p8_types.h"
/* 09682 spawn helper & wrapper (144 B, 2 funcs). */

#include "vu0.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 pos;
    float f10;
    float f14;
    int w18;
    int w1C;
} SpawnTbl_09682_0be0;

typedef struct {
    u8 pad00[0x2C];
    int idx;
} OvlArg_09682_0be0;

extern P8PObj *g_scene_work;
extern SpawnTbl_09682_0be0 g_particle_spawn_table[];
extern u8 g_ovl_mgr[];

extern int particle_mgr_start(void *, void *, int, int, float, int, int);

P8PObj *znkd_shatter_start_entry(int idx)
{
    SpawnTbl_09682_0be0 *e = &g_particle_spawn_table[idx];
    P8PObj *ctx = &g_scene_work[idx];
    P8Vec *dst;

    particle_mgr_start(g_ovl_mgr, ctx, e->w18, 0, e->f10, 0, 0);
    dst = &ctx->trans;
    MMI_COPY_VEC_A3(dst, &e->pos);
    ctx->rot.v.y = e->f14;
    return ctx;
}

void znkd_shatter_start_cb(OvlArg_09682_0be0 *arg)
{
    znkd_shatter_start_entry(arg->idx);
}
