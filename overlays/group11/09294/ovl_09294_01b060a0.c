#include "bounce_particle.h"

#include "ffx/types.h"

#include "ovl_resident.h"
extern BounceParticle *g_bounce_particle_pool;
extern s32 g_bounce_particle_pool_size;
extern ShapeDrawParams g_shape_draw_work;

extern void effect_copy_screen_camera_mtx(float (*m1)[4], float (*m2)[4]);
extern void *op_shape_draw(void *a0, ShapeDrawParams *a1);

static inline double my_fabs(double x)
{
    if (x < 0.0) {
        x = -x;
    }
    return x;
}

static inline void wrap_angle(float *ang, float delta)
{
    float a = *ang + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *ang = a;
}

void bounce_particle_pool_update(P8Task *task)
{
    float m00[4][4];
    float m40[4][4];
    float m80[4][4];
    float mC0[4][4];
    BounceParticle *p;
    ShapeDrawParams *draw_ctx;
    s32 i;

    p = g_bounce_particle_pool;
    effect_copy_screen_camera_mtx(m40, m80);
    draw_ctx = &g_shape_draw_work;
    draw_ctx->matrix = mC0;
    draw_ctx->secondMatrix = 0;

    for (i = 0; i < g_bounce_particle_pool_size; i++, p++) {
        if (p->active != 0) {
            float vy;
            float vx;
            float vz;
            ShapeFrame *ent;

            p->fallSpeed += p->gravity;
            vy = p->vy + p->fallSpeed;
            vx = p->vx;
            vz = p->vz;
            p->pos.x += vx;
            p->pos.y += vy;
            p->pos.z += vz;
            if (p->update != 0) {
                p->update(p);
            }
            if (!(p->flags & 1) && p->pos.y >= p->floorY) {
                float factor;
                if (p->vy != 0.0f && vy != 0.0f) {
                    float t = 1.0f - (-(p->pos.y - vy) / vy);
                    p->pos.x -= p->vx * t;
                    p->pos.z -= p->vz * t;
                }
                vx = p->vx;
                vz = p->vz;
                p->pos.y = p->floorY;
                factor = p->gravityFactor;
                p->gravity *= factor;
                if (my_fabs(p->vy) < my_fabs(p->gravity)) {
                    p->gravity = factor;
                    p->vy = 0.0f;
                }
                p->fallSpeed = 0.0f;
                p->vx = vx * p->friction;
                p->vz = vz * p->friction;
            }

            sceVu0UnitMatrix(m00);
            {
                float sc = p->scale;
                m00[2][2] = sc;
                m00[1][1] = sc;
                m00[0][0] = sc;
            }
            wrap_angle(&p->angle, p->angularVelocity);
            sceVu0RotMatrixZ(mC0, m00, p->angle);
            sceVu0ApplyMatrix(mC0[3], m80, (float *)&p->pos);
            sceVu0MulMatrix(mC0, m40, mC0);

            if (p->colorDuration > 0) {
                s32 cur = p->colorFrame;
                if (cur < 0) {
                    cur = -cur;
                }
                draw_ctx->color.channel[0] = ShapeChannel(&p->startColor, &p->endColor, 0, cur, p->colorDuration);
                draw_ctx->color.channel[1] = ShapeChannel(&p->startColor, &p->endColor, 1, cur, p->colorDuration);
                draw_ctx->color.channel[2] = ShapeChannel(&p->startColor, &p->endColor, 2, cur, p->colorDuration);
                draw_ctx->color.channel[3] = ShapeChannel(&p->startColor, &p->endColor, 3, cur, p->colorDuration);
                if (++p->colorFrame > p->colorDuration) {
                    p->colorDuration = 0;
                }
            } else {
                draw_ctx->color.channel[3] = 0x80;
                draw_ctx->color.channel[2] = 0x80;
                draw_ctx->color.channel[1] = 0x80;
                draw_ctx->color.channel[0] = 0x80;
            }

            ent = ShapePlayerTick(&p->animation);

            {
                s32 draw = 1;
                if (p->life < 0) {
                    draw = p->animation.playing;
                }
                if (draw == 1) {
                    draw_ctx->packet = op_shape_draw((u8 *)p->animation.data + ent->offset, draw_ctx);
                } else {
                    p->life = 1;
                }
            }
            if (p->life > 0) {
                if (--p->life == 0) {
                    p->active = 0;
                }
            }
        }
    }
}
