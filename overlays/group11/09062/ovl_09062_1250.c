#include "scene.h"
#include "ovl_resident.h"

extern void particle_mgr_free(void *, void *);

static inline double my_fabs(double x)
{
    return (x < 0.0) ? -x : x;
}

static inline void wrap_add(float *p, float d)
{
    float a = *p + d;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *p = a;
}

void spare_change_bounce_coins_task(void)
{
    BouncingCoin *c = g_bouncing_coins;
    s32 i;
    s32 div20 = 20;

    for (i = 0; i < 24; i++, c++) {
        ParticleProjectile *o;
        u16 alpha;
        float vy;

        if (c->fadeFrames == 0) {
            continue;
        }
        o = c->flight;
        if (c->state == 1) {
            if (--c->fadeFrames == 0) {
                particle_mgr_free(&g_particle_mgr, o);
                continue;
            }
            alpha = (u16)((c->fadeFrames << 12) / div20);
        } else {
            alpha = 0x1000;
        }
        o->object.channels[3] = alpha;

        wrap_add(&o->object.rot.f[0], c->spin[0]);
        wrap_add(&o->object.rot.f[1], c->spin[1]);
        wrap_add(&o->object.rot.f[2], c->spin[2]);

        c->accY += c->gravity;
        vy = c->velocity[1] + c->accY;
        o->object.trans.f[0] += c->velocity[0];
        o->object.trans.f[1] += vy;
        o->object.trans.f[2] += c->velocity[2];
        c->velocity[0] *= c->drag;
        c->velocity[2] *= c->drag;

        if (o->object.trans.f[1] >= c->floorY) {
            if (c->velocity[1] != 0.0f && vy != 0.0f) {
                float t = (float)(1.0 - my_fabs((double)(o->object.trans.f[1] - c->floorY)) / my_fabs((double)vy));
                o->object.trans.f[0] -= c->velocity[0] * t;
                o->object.trans.f[2] -= c->velocity[2] * t;
            }
            o->object.trans.f[1] = c->floorY;
            if (my_fabs((double)c->jitter) > 0.01) {
                c->velocity[0] += op_random(c->jitter);
                c->velocity[2] += op_random(c->jitter);
                c->jitter *= 0.5f;
            }
            c->spin[0] = op_random(0.47123894f);
            c->spin[1] = op_random(0.47123894f);
            c->spin[2] = op_random(0.47123894f);
            c->velocity[1] = -vy * c->bounce;
            if (my_fabs((double)c->velocity[1]) < (double)c->gravity) {
                c->velocity[0] *= 0.5f;
                c->velocity[2] *= 0.5f;
                c->velocity[1] = 0.0f;
                c->gravity = 0.0f;
            }
            c->accY = 0.0f;
            c->state = 1;
        }
    }
}
