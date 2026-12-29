#include "shared/particle/projectile/projectile_flight.h"
#include "ffx/types.h"
#include "shared/camera/camera_math.h"
#include "vu0.h"
#include "shared/battle/effect_api.h"
#include "ffx/funcs_chr.h"

extern ShapeDrawParams g_shape_draw_work;
extern FlightParticle *g_simple_particle_pool;
extern int g_simple_particle_pool_size;
extern int g_active_particle_count;


void simple_particle_pool_update(P8Task *task)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float m3[4][4];
    float m4[4][4];
    FlightParticle *item;
    ShapeDrawParams *ctx;
    int i;
    int active;

    item = g_simple_particle_pool;
    active = 0;
    effect_copy_screen_camera_mtx(m1, m2);
    ctx = &g_shape_draw_work;
    ctx->matrix = m3;
    sceVu0UnitMatrix(m0);

    for (i = 0; i < g_simple_particle_pool_size; i++, item++) {
        if (item->active != 0) {
            ShapeAnimation *data;
            ShapeFrame *key;
            float sc;

            active++;
            VU0_ADD_XYZ_INPLACE(&item->pos, item->velocity);

            sc = item->scale;
            m0[2][2] = sc;
            m0[1][1] = sc;
            m0[0][0] = sc;
            sceVu0RotMatrixZ(m3, m0, item->rotZ);
            sceVu0ApplyMatrix(m3[3], m2, (float *)&item->pos);

            ctx->secondMatrix = 0;
            if (item->flags & 1) {
                sceVu0CopyMatrix(m4, m3);
                m4[3][2] += item->zOffset;
                sceVu0MulMatrix(m4, m1, m4);
                ctx->secondMatrix = m4;
            }
            sceVu0MulMatrix(m3, m1, m3);

            if (item->colorDuration > 0) {
                int t = item->colorFrame;
                if (t < 0) {
                    t = -t;
                }
                SHAPE_RGBA(*ctx)[0] = ShapeChannel(&item->startColor, &item->endColor, 0, t, item->colorDuration);
                SHAPE_RGBA(*ctx)[1] = ShapeChannel(&item->startColor, &item->endColor, 1, t, item->colorDuration);
                SHAPE_RGBA(*ctx)[2] = ShapeChannel(&item->startColor, &item->endColor, 2, t, item->colorDuration);
                SHAPE_RGBA(*ctx)[3] = ShapeChannel(&item->startColor, &item->endColor, 3, t, item->colorDuration);
                if (++item->colorFrame > item->colorDuration) {
                    item->colorDuration = 0;
                }
            } else {
                ctx->color = item->endColor.packed;
            }

            data = item->animation.data;
            key = ShapePlayerTick(&item->animation);
            {
                int draw = 1;
                if (item->life < 0) {
                    draw = item->animation.playing;
                }
                if (draw == 1) {
                    ctx->packet = op_shape_draw((u8 *)data + key->offset, ctx);
                } else {
                    item->life = 1;
                }
            }
            if (item->life > 0) {
                if (--item->life == 0) {
                    item->active = 0;
                }
            }
        }
    }
    g_active_particle_count = active;
}
