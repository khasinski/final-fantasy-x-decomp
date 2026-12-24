#include "particle_projectile.h"
#include "vu0.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern s32 g_throw_bones[];
extern s32 g_coin_values[];
extern s32 g_coin_particle_ids[];
extern float g_coin_impact_scales[];
extern u8 g_coin_throw_sound_cmds[];
extern P8PObj g_path_particles[];
extern CoinEffect *g_coins;
extern u8 g_coin_throw_sound_seq[];
extern P8PppMgr g_particle_mgr[];
extern u8 g_effect_oef2_data[];

extern s32 effect_target_get_chr_id(s32);
extern s32 MsGetBtlGilAmount(s32);
extern s32 effect_get_caster_chr_id(void);
extern void effect_target_get_bone_pos(s32, s32, s32, void *);
extern void effect_target_get_pos(s32, void *, s32);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern float vec3_distance(void *, void *);
extern void sceVu0DivVectorXYZ(void *, void *, float);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern float effect_target_get_width(s32);
extern float effect_target_get_ground_y(s32);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void particle_projectile_start(void *, s32, float);
extern void effect_script_particles_poll(P8Task *);
extern void particle_step_euler_angles_cb(ParticleProjectile *);
extern void spare_change_uw_coin_hit_cb(ParticleProjectile *);

void spare_change_uw_throw_coins_task(P8Task *task)
{
    Vec4 v00;
    Vec4 v10;
    Vec4 v20;
    Vec4 v30;
    Vec4 v40;
    s32 s5;
    s32 s0;
    s32 s6;
    s32 i;
    CoinEffect *coin;
    s32 s3;
    float fs2;
    float fs0f;
    P8PppMgr *mgr;

    if (--task->arg.value > 0) {
        return;
    }

    s5 = MsGetBtlGilAmount(effect_target_get_chr_id(-1));
    if (s5 < 0) {
        s5 = 1;
    }
    if (s5 >= 10000) {
        s5 = 9999;
    }

    {
        s32 r = effect_get_caster_chr_id();
        effect_target_get_bone_pos(-1, g_throw_bones[r], 0, &v00);
    }
    effect_target_get_pos(0, &v10, 4);
    vec3_dir_to_pitch_yaw(&v20, &v00, &v10);
    s0 = (s32)(vec3_distance(&v00, &v10) / 3.0f);

    if (s5 >= 6000) {
        s6 = 3;
    } else if (s5 >= 3000) {
        s6 = 2;
    } else if (s5 >= 1000) {
        s6 = 1;
    } else {
        s6 = 0;
    }

    mgr = g_particle_mgr;
    if (s6 > 0) {
        s32 step;
        s32 delay;
        P8PObj *p;
        sceVu0SubVector(&v30, &v10, &v00);
        sceVu0DivVectorXYZ(&v30, &v30, (float)s6 + 1.0f);
        copy_vec(&v40, &v00);
        step = s0 / (s6 + 1);
        delay = step;
        p = g_path_particles;
        for (i = 0; i < s6; i++, p++) {
            P8PObj *r = particle_mgr_start(mgr, p, 8, delay, 0, 0, 0.0075f);
            sceVu0AddVector(&v40, &v40, &v30);
            copy_vec(&p->trans.q, &v40);
            p->trans.f[3] = 1.0f;
            p->rot.v.x = v20.x;
            p->rot.v.y = v20.y;
            *(p->rot.f + 2) = op_random(3.1415927f);
            r->channels[3] = 0x800;
            delay += step;
        }
    }

    coin = g_coins;
    s3 = 0;
    v20.x = 0.0f;
    i = 0;
    fs2 = -effect_target_get_width(0) * 0.5f;
    fs0f = effect_target_get_ground_y(0);
    while (s5 > 0) {
        float d;
        if (s5 < g_coin_values[i]) {
            i++;
            if (i >= 7) {
                break;
            }
            continue;
        }
        if (s3 >= 24) {
            break;
        }
        particle_mgr_start(mgr, &coin->flight.object, g_coin_particle_ids[i], 0, 0, 0, 0.01f);
        copy_vec(&coin->flight.object.trans.q, &v00);
        copy_vec(coin->flight.target, &v10);
        d = 3.0f;
        v30.x = op_random(5.0f);
        v30.y = op_random(5.0f);
        v30.z = fs2 + op_random(d);
        vec3_add_rotated_offset(&v20, coin->flight.target, &v30);
        if (fs0f < coin->flight.target[1]) {
            coin->flight.target[1] = fs0f;
        }
        coin->flight.manager = g_particle_mgr;
        coin->flight.delay = -1;
        coin->flight.onMove = particle_step_euler_angles_cb;
        coin->flight.onHit = spare_change_uw_coin_hit_cb;
        coin->flight.flags = 2;
        coin->flight.index = s3;
        if (s3 == 0) {
            effect_sound_seq_init(g_coin_throw_sound_seq, g_effect_oef2_data, g_coin_throw_sound_cmds);
            coin->flight.object.attachment = g_coin_throw_sound_seq;
        } else {
            d += op_random(1.0f);
        }
        particle_projectile_start(&coin->flight, 1, d);
        s3++;
        coin->spin[0] = op_random(0.31415927f);
        coin->spin[1] = op_random(0.31415927f);
        coin->spin[2] = op_random(0.31415927f);
        coin->impactScale = g_coin_impact_scales[i];
        s5 -= g_coin_values[i];
        coin++;
    }

    task->top->fn = effect_script_particles_poll;
}
