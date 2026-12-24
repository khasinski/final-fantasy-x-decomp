#include "wakizashi.h"
#include "ovl_resident.h"
#include "externs.h"
#include "vector_ops.h"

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

void wakizashi_waves_launch(void)
{
    P8Vec casterPos;
    P8Vec targetPos;
    WakizashiScene *scene = g_scene;
    ParticleProjectile *wave = scene->waves;
    int i;

    effect_target_get_pos(-1, &casterPos, 3);
    for (i = 0; i < g_targets.count; i++, wave++) {
        float minY;
        float distance;
        int mode;
        float scale;
        float yaw;
        P8PObj *hit;
        P8SoundSequence *sound;

        effect_target_get_pos(i, &targetPos, 3);
        minY = casterPos.v.y - 1.0f;
        targetPos.v.y = casterPos.v.y;
        copy_vec(&wave->object.trans, &casterPos);
        copy_vec(wave->target, &targetPos);

        wave->onMove = wakizashi_wave_trail_cb;
        wave->onHit = 0;
        wave->delay = 0;
        wave->flags = 2;
        particle_projectile_start(wave, 1, 20.0f);

        wave->target[0] += wave->velocity[0] * 4.0f;
        wave->target[1] += wave->velocity[1] * 4.0f;
        wave->target[2] += wave->velocity[2] * 4.0f;

        hit = &scene->hits[i];
        distance = vec3_distance(&casterPos, &targetPos) + 10.0f;
        if (effect_target_is_flying(i) == 0) {
            mode = 2;
            targetPos.v.y -= 1.0f;
        } else {
            effect_target_get_pos(i, &targetPos, 1);
            mode = 1;
            if (minY < targetPos.v.y) {
                targetPos.v.y = minY;
            }
        }

        scale = (op_random(0.3f) + 1.0f) * 0.036f;
        particle_mgr_start(g_particle_mgr, hit, mode, (int)(distance / 20.0f), 0, particle_apply_damage, scale);
        hit->on_tick = wakizashi_hit_vibrate_cb;
        hit->param.chr = effect_target_get_chr_id(i);
        copy_vec(&hit->trans, &targetPos);

        yaw = wave->object.rot.v.y + 3.1415927f;
        if (yaw > 3.1415927f) {
            yaw -= 6.2831855f;
        } else if (yaw < -3.1415927f) {
            yaw += 6.2831855f;
        }
        hit->rot.v.y = yaw;

        sound = &scene->hitSounds[i].sound;
        effect_sound_seq_init(sound, g_effect_oef2_data, g_hit_sound_cmds);
        hit->attachment = sound;
    }
}
