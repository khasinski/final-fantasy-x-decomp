#include "scene.h"
#include "ovl_resident.h"

extern u8 g_coin_hit_sound_seq[];
extern u8 g_effect_oef2_data[];
extern u8 g_coin_hit_sound_cmds[];
extern void effect_apply_damage_all(P8PObj *);

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_sound_seq_init(void *, void *, void *);
extern void particle_mgr_free(void *, void *);

void spare_change_uw_coin_hit_cb(ParticleProjectile *obj)
{
    float mat[16];
    float vec[4];
    CoinEffect *base;
    P8PObj *sub;
    DriftingCoin *s;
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
        particle_mgr_start(&g_particle_mgr, sub, 7, base->impactScale, 0, 0, cb);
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
    s->spin[0] = op_random(0.4f);
    s->spin[1] = op_random(0.4f);
    s->spin[2] = op_random(0.4f);
    s->spin[3] = 0.0f;

    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, op_random(3.1415927f));
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = op_random_p(0.5f);
    vec[3] = 1.0f;
    sceVu0ApplyMatrix(vec, mat, vec);

    s->velocity[0] = vec[0];
    s->velocity[1] = -op_random_p(0.5f);
    s->velocity[2] = vec[2];
    s->velocity[3] = 0.0f;

    s->velocity[0] = obj->velocity[0] * 0.1f + vec[0];
    s->velocity[1] = -op_random_p(0.5f);
    s->velocity[2] = obj->velocity[2] * 0.1f + vec[2];
    s->velocity[3] = 0.0f;

    s->flight = obj;
    s->driftY = 0.2f;
    s->drag = 0.92f;
    s->fadeFrames = 20;
    s->holdFrames = 30;
}

void spare_change_uw_drift_coins_task(P8Task *task)
{
    DriftingCoin *s;
    ParticleProjectile *obj;
    int i;
    float *p;
    float a;
    double d;

    s = g_drifting_coins;
    for (i = 0; i < 24; i++, s++) {
        u16 h;
        if (s->fadeFrames == 0) {
            continue;
        }
        obj = s->flight;
        if (s->holdFrames == 0) {
            if (--s->fadeFrames == 0) {
                particle_mgr_free(&g_particle_mgr, obj);
                continue;
            }
            h = (u16)((s->fadeFrames << 12) / 20);
        } else {
            s->holdFrames--;
            h = 0x1000;
        }
        obj->object.channels[3] = h;

        {
            float d0 = s->spin[0];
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
            float d1 = s->spin[1];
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
            float d2 = s->spin[2];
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
            float vy = s->velocity[1] + s->driftY;
            obj->object.trans.f[0] += s->velocity[0];
            obj->object.trans.f[1] += vy;
            obj->object.trans.f[2] += s->velocity[2];
        }

        s->velocity[0] *= s->drag;
        s->velocity[1] *= s->drag;
        s->velocity[2] *= s->drag;

        d = s->spin[0];
        if (d < 0.0) d = -d;
        if (d > (double)0.1f) {
            s->spin[0] *= 0.9f;
        }
        d = s->spin[1];
        if (d < 0.0) d = -d;
        if (d > (double)0.1f) {
            s->spin[1] *= 0.9f;
        }
        d = s->spin[2];
        if (d < 0.0) d = -d;
        if (d > (double)0.1f) {
            s->spin[2] *= 0.9f;
        }
    }
}
