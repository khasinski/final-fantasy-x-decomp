#include "sequence.h"
#include "particle_projectile.h"
#include "vu0.h"
#include "ovl_resident.h"

extern Sequence g_breath_sequence;
extern int g_target_count;
extern const P8MotCmd g_breath_motion_cmds[], g_last_breath_motion_cmds[];
extern P8PppMgr g_particle_mgr;
extern P8PObj g_breath_start_particles[], g_hit_particles[];
extern ParticleProjectile g_breath_projectiles[];
extern u8 g_projectile_sound_seqs[][64], g_effect_oef2_data[], g_projectile_sound_cmds[];
extern void effect_caster_face_target(int, int, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void particle_mgr_start(P8PppMgr *, void *, int, int, int, void (*)(P8PObj *), float);
extern void effect_target_get_pos(int, float *, int);
extern float effect_target_get_yaw(int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern void burst_breath_emit_sparks_cb(ParticleProjectile *);
extern void particle_apply_damage(P8PObj *);
extern void **particle_mgr_get_shape_anim(P8PppMgr *, int);
extern void animated_trail_init(AnimatedTrail *, void *, float *);
extern void particle_projectile_start(ParticleProjectile *, int, float);

void ovl_09215_sequence(void)
{
    Sequence *state = &g_breath_sequence;
    int index, frames;
    float delta[4] __attribute__((aligned(16)));
    float distance;
    P8PObj *effect;
    ParticleProjectile *burst;
    void *model;

    if (state->delay > 0)
        state->delay--;
    if (state->delay != 0)
        return;

    switch (state->phase) {
    case 0:
        if (state->index < g_target_count) {
            effect_caster_face_target(state->index, 2, 11);
            state->index++;
            state->delay = 15;
            state->phase = 1;
        } else {
            state->done = 1;
            state->phase = 3;
        }
        break;
    case 1:
        if (state->index < g_target_count)
            effect_motion_seq_init(-1, &state->motion, g_breath_motion_cmds);
        else
            effect_motion_seq_init(-1, &state->motion, g_last_breath_motion_cmds);
        state->delay = 14;
        state->phase = 2;
        break;
    case 2:
        index = state->index - 1;
        effect = &g_breath_start_particles[index];
        particle_mgr_start(&g_particle_mgr, effect, 2, 0, 0, 0, 0.1f);
        effect_target_get_pos(-1, effect->trans.f, 2);
        effect->rot.v.y = effect_target_get_yaw(-1);
        effect->trans.v.y += 11.0f;
        effect->offset.v.z -= 17.0f;

        burst = &g_breath_projectiles[index];
        particle_mgr_start(&g_particle_mgr, burst, 0, 0, 0, 0, 0.11f);
        effect_target_get_pos(-1, burst->object.trans.f, 2);
        effect_target_get_pos(index, burst->target, 1);
        model = g_projectile_sound_seqs[index];
        effect_sound_seq_init(model, g_effect_oef2_data, g_projectile_sound_cmds);
        burst->object.attachment = model;
        vec3_dir_to_pitch_yaw(burst->object.rot.f, burst->object.trans.f, burst->target);
        burst->object.rot.v.x = 0.0f;
        delta[2] = -17.0f;
        delta[0] = 0.0f;
        delta[1] = 0.0f;
        vec3_add_rotated_offset(burst->object.rot.f, burst->object.trans.f, delta);
        burst->object.trans.v.y += 11.0f;
        burst->onMove = burst_breath_emit_sparks_cb;
        burst->delay = -1;
        burst->flags = 1;
        burst->trailScale = 0.11f;
        burst->manager = &g_particle_mgr;
        burst->onHit = 0;
        burst->index = index;
        animated_trail_init(&burst->trail, *particle_mgr_get_shape_anim(&g_particle_mgr, 0), burst->object.trans.f);
        burst->trail.steps = 56;
        burst->trail.spacing = 0.8f;
        burst->trail.startColor.rgba[3] = 16;
        burst->trail.startScale = 1.4f;
        burst->trail.endScale = 0.5f;
        particle_projectile_start(burst, 1, 6.0f);

        sceVu0SubVector(delta, burst->object.trans.f, burst->target);
        VU0_LENGTH_XYZ_A3(distance, delta);
        frames = (int)(distance / 6.0f);
        if (frames >= 2)
            frames--;
        effect = &g_hit_particles[index];
        particle_mgr_start(&g_particle_mgr, effect, 1, frames, 0, particle_apply_damage, 0.14f);
        effect_target_get_pos(index, effect->trans.f, 1);
        effect->rot.v.y = effect_target_get_yaw(index);
        effect->param.chr = effect_target_get_chr_id(index);
        state->phase = 0;
        break;
    }
}
