/* 09290 arc update + splash callback (724 B, 2 funcs). */

#include "common.h"

#include "shared/battle/resident_api.h"
#include "spray_arc_status.h"
#include "shared/battle/effect_api.h"
#include "scene.h"

typedef struct {
    u8 pad00[0x60];
    float s60[3];
    u8 pad6C[0x54];
    float rot[4];
    float pos[4];
    u8 padE0[0x2C];
    void *w10C;
} SprayPartCtx;

typedef struct {
    u8 pad00[0x24];
    void *w24;
} SprayCbTbl;

typedef struct {
    u8 pad00[0x0C];
    int life;
    u8 pad10[0xD0];
    float pos[3];
} ToxicSprayDroplet;

extern SprayCbTbl g_splash_part_callbacks;
extern ToxicSprayArc g_spray_arc;
extern float g_splash_floor_y;
extern u8 g_puddle_slot_used[12];
extern P8PppMgr g_ovl_mgr;
extern SprayPartCtx g_projectile_particle;
extern SprayPartCtx g_splash_particle;

extern void sceVu0CopyVectorXYZ(float *, float *);
extern void sceVu0InterVectorXYZ(float *, float *, float *, float);

void toxic_spray_droplet_hit_cb(ToxicSprayDroplet *);
extern SprayPartCtx *toxic_spray_puddle_alloc(void);

void toxic_spray_arc_task(P8Task *task)
{
    float tmp[4];
    ToxicSprayArc *arc = &g_spray_arc;
    SprayPartCtx *ctx;

    if (arc->delay != 0) {
        arc->delay--;
        return;
    }

    if (arc->splashTimer > 0) {
        arc->splashTimer--;
    }
    if (arc->splashTimer == 0) {
        int i;

        ctx = &g_splash_particle;
        particle_mgr_start(&g_ovl_mgr, ctx, 2, 0.23f, 0, 0, 0);
        sceVu0CopyVector(ctx->pos, arc->targetPos);
        ctx->w10C = &g_splash_part_callbacks;
        g_splash_part_callbacks.w24 = (void *)toxic_spray_droplet_hit_cb;
        effect_target_get_pos(0, tmp, 0);
        g_splash_floor_y = tmp[1];
        for (i = 0; i < 12; i++) {
            g_puddle_slot_used[i] = 0;
        }
        arc->splashTimer = -1;
    }

    ctx = &g_projectile_particle;
    sceVu0InterVectorXYZ(ctx->pos, arc->targetPos, arc->startPos, arc->progress);
    ctx->pos[1] -= bezier_eval_quad(0.0f, 30.0f, 0.0f, arc->progress);
    arc->progress += 0.05f;
    if (arc->progress >= 1.0f) {
        g_spray_arc_done = 1;
        effect_task_free(task);
    }
}

void toxic_spray_droplet_hit_cb(ToxicSprayDroplet *part)
{
    float m[16];
    float v[4];
    float *pos = part->pos;
    SprayPartCtx *ctx = &g_splash_particle;

    sceVu0UnitMatrix(m);
    m[0] = ctx->s60[0];
    m[5] = ctx->s60[1];
    m[10] = ctx->s60[2];
    sceVu0RotMatrix(m, m, ctx->rot);
    sceVu0CopyVectorXYZ(&m[12], ctx->pos);

    v[0] = part->pos[0];
    v[1] = pos[1];
    v[2] = pos[2];
    v[3] = 1.0f;
    sceVu0ApplyMatrix(v, m, v);

    if (v[1] >= g_splash_floor_y) {
        ctx = toxic_spray_puddle_alloc();
        if (ctx != 0) {
            particle_mgr_start(&g_ovl_mgr, ctx, 3, 0.3f, 0, 0, 0);
            ctx->pos[0] = v[0];
            ctx->pos[1] = g_splash_floor_y - 2.0f;
            ctx->pos[2] = v[2];
        }
        part->life = (int)0xFFFF0000;
    }
}
