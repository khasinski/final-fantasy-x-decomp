/* 09290 arc update + splash callback (724 B, 2 funcs). */

#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    float p0[4];
    float p1[4];
    float t;
    int w24;
    int w28;
} OvlArc_09290_0d48;

typedef struct {
    u8 pad00[0x60];
    float s60[3];
    u8 pad6C[0x54];
    float rot[4];
    float pos[4];
    u8 padE0[0x2C];
    void *w10C;
} OvlCtx_09290_0d48;

typedef struct {
    u8 pad00[0x24];
    void *w24;
} OvlCbTbl;

typedef struct {
    u8 pad00[0x0C];
    int w0C;
    u8 pad10[0xD0];
    float pos[3];
} OvlPart_09290_0d48;

extern OvlCbTbl g_splash_part_callbacks;
extern OvlArc_09290_0d48 g_spray_arc;
extern float g_splash_floor_y;
extern u8 g_puddle_slot_used[12];
extern u8 g_ovl_mgr[];
extern OvlCtx_09290_0d48 g_projectile_particle;
extern OvlCtx_09290_0d48 g_splash_particle;

extern void sceVu0CopyVectorXYZ(float *, float *);
extern void sceVu0InterVectorXYZ(float *, float *, float *, float);

extern void fn_ovl_0ee8(OvlPart_09290_0d48 *);
extern OvlCtx_09290_0d48 *toxic_spray_puddle_alloc(void);
extern void effect_task_free(void *);
extern float bezier_eval_quad(float, float, float, float);

void toxic_spray_arc_task(void *task)
{
    float tmp[4];
    OvlArc_09290_0d48 *arc = &g_spray_arc;
    OvlCtx_09290_0d48 *ctx;

    if (arc->w28 != 0) {
        arc->w28--;
        return;
    }

    if (arc->w24 > 0) {
        arc->w24--;
    }
    if (arc->w24 == 0) {
        u8 *q;
        int i;

        ctx = &g_splash_particle;
        particle_mgr_start(g_ovl_mgr, ctx, 2, 0.23f, 0, 0, 0);
        sceVu0CopyVector(ctx->pos, arc->p0);
        ctx->w10C = &g_splash_part_callbacks;
        g_splash_part_callbacks.w24 = (void *)fn_ovl_0ee8;
        effect_target_get_pos(0, tmp, 0);
        g_splash_floor_y = tmp[1];
        for (i = 0; i < 12; i++) {
            g_puddle_slot_used[i] = 0;
        }
        arc->w24 = -1;
    }

    ctx = &g_projectile_particle;
    sceVu0InterVectorXYZ(ctx->pos, arc->p0, arc->p1, arc->t);
    ctx->pos[1] -= bezier_eval_quad(0.0f, 30.0f, 0.0f, arc->t);
    arc->t += 0.05f;
    if (arc->t >= 1.0f) {
        g_spray_arc_done = 1;
        effect_task_free(task);
    }
}

void toxic_spray_droplet_hit_cb(OvlPart_09290_0d48 *part)
{
    float m[16];
    float v[4];
    float *pos = part->pos;
    OvlCtx_09290_0d48 *ctx = &g_splash_particle;

    sceVu0UnitMatrix(m);
    m[0] = ((float *)ctx->s60)[0];
    m[5] = ((float *)ctx->s60)[1];
    m[10] = ((float *)ctx->s60)[2];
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
            particle_mgr_start(g_ovl_mgr, ctx, 3, 0.3f, 0, 0, 0);
            ctx->pos[0] = v[0];
            ctx->pos[1] = g_splash_floor_y - 2.0f;
            ctx->pos[2] = v[2];
        }
        part->w0C = (int)0xFFFF0000;
    }
}
