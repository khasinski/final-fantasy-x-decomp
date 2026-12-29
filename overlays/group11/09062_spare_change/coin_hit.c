#include "coin_motion.h"
#include "shared/battle/effect_api.h"
#include "shared/math/effect_interpolation.h"
#include "shared/battle/resident_api.h"

extern u8 g_coin_hit_sound_seq[];
extern u8 g_effect_oef2_data[];
extern u8 g_coin_hit_sound_cmds[];

void spare_change_coin_hit_cb(ParticleProjectile *obj)
{
    float mat[16];
    float vec[4];
    CoinEffect *base;
    P8PObj *sub;
    BouncingCoin *s;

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
    *(sub->rot.f + 1) = wrapped_angle(obj->object.rot.v.y + 3.1415927f);
    if (obj->index == 0) {
        effect_sound_seq_init(g_coin_hit_sound_seq, g_effect_oef2_data, g_coin_hit_sound_cmds);
        sub->attachment = g_coin_hit_sound_seq;
    }

    s = &g_bouncing_coins[obj->index];
    s->spin[0] = op_random(0.8f);
    s->spin[1] = op_random(0.8f);
    s->spin[2] = op_random(0.8f);
    s->spin[3] = 0.0f;

    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, op_random(3.1415927f));
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = op_random_p(1.5f) + 0.5f;
    vec[3] = 1.0f;
    sceVu0ApplyMatrix(vec, mat, vec);

    s->velocity[0] = vec[0];
    s->velocity[1] = -op_random_p(1.8f);
    s->velocity[2] = vec[2];
    s->velocity[3] = 0.0f;

    s->flight = obj;
    s->accY = 0.0f;
    s->gravity = 0.15f;
    s->floorY = effect_target_get_ground_y(0) - 1.0f;
    s->drag = 0.95f;
    s->bounce = 0.6f;
    s->jitter = op_random_p(1.0f);
    s->fadeFrames = 20;
    s->state = 0;
}
