#include "wakizashi.h"
#include "ovl_resident.h"
#include "externs.h"
#include "vu0.h"

extern u8 g_hit_sound_cmds[];
extern P8Targets g_targets;

extern void effect_target_get_pos(int, P8Vec *, int);
extern void wakizashi_wave_trail_cb(ParticleProjectile *);
extern void particle_projectile_start(void *, int, float);
extern float vec3_distance(P8Vec *, P8Vec *);
extern int effect_target_is_flying(int);
extern void particle_apply_damage(P8PObj *);
extern int particle_mgr_start(void *, void *, int, int, int, P8PObjFn, float);
extern void wakizashi_hit_vibrate_cb(P8PObj *);
extern s32 effect_target_get_chr_id(int);
extern void effect_sound_seq_init(void *, void *, void *);

static __inline__ void copy_q(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void wakizashi_waves_launch(void)
{
    P8Vec from;
    P8Vec to;
    WakizashiScene *scene = g_scene;
    ParticleProjectile *wave = scene->waves;
    int i;

    effect_target_get_pos(-1, &from, 3);
    for (i = 0; i < g_targets.count; i++, wave++) {
        float minY;
        float dist;
        int mode;
        float rate;
        float ang;
        P8PObj *hit;
        P8SoundSequence *sound;

        effect_target_get_pos(i, &to, 3);
        minY = from.v.y - 1.0f;
        to.v.y = from.v.y;
        copy_q(&wave->object.trans, &from);
        copy_q(wave->target, &to);

        wave->onMove = wakizashi_wave_trail_cb;
        wave->onHit = 0;
        wave->delay = 0;
        wave->flags = 2;
        particle_projectile_start(wave, 1, 20.0f);

        wave->target[0] += wave->velocity[0] * 4.0f;
        wave->target[1] += wave->velocity[1] * 4.0f;
        wave->target[2] += wave->velocity[2] * 4.0f;

        hit = &scene->hits[i];
        dist = vec3_distance(&from, &to) + 10.0f;
        if (effect_target_is_flying(i) == 0) {
            mode = 2;
            to.v.y -= 1.0f;
        } else {
            effect_target_get_pos(i, &to, 1);
            mode = 1;
            if (minY < to.v.y) {
                to.v.y = minY;
            }
        }

        rate = (op_random(0.3f) + 1.0f) * 0.036f;
        particle_mgr_start(g_particle_mgr, hit, mode, (int)(dist / 20.0f), 0, particle_apply_damage, rate);
        hit->on_tick = wakizashi_hit_vibrate_cb;
        hit->param.chr = effect_target_get_chr_id(i);
        copy_q(&hit->trans, &to);

        ang = wave->object.rot.v.y + 3.1415927f;
        if (ang > 3.1415927f) {
            ang -= 6.2831855f;
        } else if (ang < -3.1415927f) {
            ang += 6.2831855f;
        }
        hit->rot.v.y = ang;

        sound = &scene->hitSounds[i].sequence;
        effect_sound_seq_init(sound, g_effect_oef2_data, g_hit_sound_cmds);
        hit->attachment = sound;
    }
}
