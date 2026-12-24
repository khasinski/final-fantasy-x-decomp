#include "particle_projectile.h"

#include "ovl_resident.h"
typedef struct {
    float rot[4];
    float vel[4];
    ParticleProjectile *obj;
    float f24;
    float f28;
    int w2C;
    int w30;
    u8 pad34[0x0C];
} Ovl09063Slot40;

extern CoinEffect *g_coins;
extern Ovl09063Slot40 *g_drifting_coins;
extern P8PppMgr g_particle_mgr[];
extern u8 g_coin_hit_sound_seq[];
extern u8 g_effect_oef2_data[];
extern u8 g_coin_hit_sound_cmds[];
extern void effect_apply_damage_all(P8PObj *);

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void effect_sound_seq_init(void *, void *, void *);
extern void particle_mgr_free(void *, void *);

void spare_change_uw_coin_hit_cb(ParticleProjectile *obj)
{
    float mat[16];
    float vec[4];
    CoinEffect *base;
    P8PObj *sub;
    Ovl09063Slot40 *s;
    float ang;

    base = &g_coins[obj->index];
    sub = &base->impact;
    {
        P8PObjFn cb;
        if (obj->index == 0) {
            cb = effect_apply_damage_all;
        } else {
            cb = 0;
        }
        particle_mgr_start(g_particle_mgr, sub, 7, 0, 0, cb, base->impactScale);
    }
    sceVu0CopyVector(sub->trans.f, obj->target);
    ang = obj->object.rot.v.y + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *(sub->rot.f + 1) = ang;
    if (obj->index == 0) {
        effect_sound_seq_init(g_coin_hit_sound_seq, g_effect_oef2_data, g_coin_hit_sound_cmds);
        sub->attachment = g_coin_hit_sound_seq;
    }

    s = &g_drifting_coins[obj->index];
    s->rot[0] = op_random(0.4f);
    s->rot[1] = op_random(0.4f);
    s->rot[2] = op_random(0.4f);
    s->rot[3] = 0.0f;

    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, op_random(3.1415927f));
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = op_random_p(0.5f);
    vec[3] = 1.0f;
    sceVu0ApplyMatrix(vec, mat, vec);

    s->vel[0] = vec[0];
    s->vel[1] = -op_random_p(0.5f);
    s->vel[2] = vec[2];
    s->vel[3] = 0.0f;

    s->vel[0] = obj->velocity[0] * 0.1f + vec[0];
    s->vel[1] = -op_random_p(0.5f);
    s->vel[2] = obj->velocity[2] * 0.1f + vec[2];
    s->vel[3] = 0.0f;

    s->obj = obj;
    s->f24 = 0.2f;
    s->f28 = 0.92f;
    s->w2C = 20;
    s->w30 = 30;
}

void spare_change_uw_drift_coins_task(void)
{
    Ovl09063Slot40 *s;
    ParticleProjectile *obj;
    int i;
    float *p;
    float a;
    double d;

    s = g_drifting_coins;
    for (i = 0; i < 24; i++, s++) {
        u16 h;
        if (s->w2C == 0) {
            continue;
        }
        obj = s->obj;
        if (s->w30 == 0) {
            if (--s->w2C == 0) {
                particle_mgr_free(g_particle_mgr, obj);
                continue;
            }
            h = (u16)((s->w2C << 12) / 20);
        } else {
            s->w30--;
            h = 0x1000;
        }
        obj->object.channels[3] = h;

        {
            float d0 = s->rot[0];
            p = &obj->object.rot.v.x;
            a = *p + d0;
            if (a > 3.1415927f) {
                a -= 6.2831855f;
            } else if (a < -3.1415927f) {
                a += 6.2831855f;
            }
            *p = a;
        }

        {
            float d1 = s->rot[1];
            p = &obj->object.rot.v.y;
            a = *p + d1;
            if (a > 3.1415927f) {
                a -= 6.2831855f;
            } else if (a < -3.1415927f) {
                a += 6.2831855f;
            }
            *p = a;
        }

        {
            float d2 = s->rot[2];
            p = &obj->object.rot.v.z;
            a = *p + d2;
            if (a > 3.1415927f) {
                a -= 6.2831855f;
            } else if (a < -3.1415927f) {
                a += 6.2831855f;
            }
            *p = a;
        }

        {
            float vy = s->vel[1] + s->f24;
            obj->object.trans.f[0] += s->vel[0];
            obj->object.trans.f[1] += vy;
            obj->object.trans.f[2] += s->vel[2];
        }

        s->vel[0] *= s->f28;
        s->vel[1] *= s->f28;
        s->vel[2] *= s->f28;

        d = s->rot[0];
        if (d < 0.0) d = -d;
        if (d > (double)0.1f) {
            s->rot[0] *= 0.9f;
        }
        d = s->rot[1];
        if (d < 0.0) d = -d;
        if (d > (double)0.1f) {
            s->rot[1] *= 0.9f;
        }
        d = s->rot[2];
        if (d < 0.0) d = -d;
        if (d > (double)0.1f) {
            s->rot[2] *= 0.9f;
        }
    }
}
