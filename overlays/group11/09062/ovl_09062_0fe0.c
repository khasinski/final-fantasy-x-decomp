#include "particle_projectile.h"

#include "ovl_resident.h"
typedef struct {
    float rot[4];
    float vel[4];
    ParticleProjectile *obj;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    int w3C;
    int w40;
    u8 pad44[0x0C];
} Ovl09062Slot50;

extern CoinEffect *g_coins;
extern Ovl09062Slot50 *g_bouncing_coins;
extern P8PppMgr g_particle_mgr[];
extern u8 g_coin_hit_sound_seq[];
extern u8 g_effect_oef2_data[];
extern u8 g_coin_hit_sound_cmds[];
extern void effect_apply_damage_all(P8PObj *);

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void effect_sound_seq_init(void *, void *, void *);
extern float effect_target_get_ground_y(int);

void spare_change_coin_hit_cb(ParticleProjectile *obj)
{
    float mat[16];
    float vec[4];
    CoinEffect *base;
    P8PObj *sub;
    Ovl09062Slot50 *s;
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

    s = &g_bouncing_coins[obj->index];
    s->rot[0] = op_random(0.8f);
    s->rot[1] = op_random(0.8f);
    s->rot[2] = op_random(0.8f);
    s->rot[3] = 0.0f;

    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, op_random(3.1415927f));
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = op_random_p(1.5f) + 0.5f;
    vec[3] = 1.0f;
    sceVu0ApplyMatrix(vec, mat, vec);

    s->vel[0] = vec[0];
    s->vel[1] = -op_random_p(1.8f);
    s->vel[2] = vec[2];
    s->vel[3] = 0.0f;

    s->obj = obj;
    s->f24 = 0.0f;
    s->f28 = 0.15f;
    s->f2C = effect_target_get_ground_y(0) - 1.0f;
    s->f30 = 0.95f;
    s->f34 = 0.6f;
    s->f38 = op_random_p(1.0f);
    s->w3C = 20;
    s->w40 = 0;
}
