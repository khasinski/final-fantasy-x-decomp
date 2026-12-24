#include "sequence.h"
#include "vu0.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0xC0];
    float angle, heading;
    u8 padC8[8];
    float pos[4], rot[4];
    u8 padF0[0x20];
    void *model;
    u8 pad114[12];
    int handle;
    u8 pad124[12];
} Effect_09215;

typedef struct Burst_09215 {
    Effect_09215 effect;
    u8 particle[0x213], mode;
    u8 pad344[4];
    float sizeX, sizeY, sizeZ;
    int pad354, duration, pad35C;
    float target[4];
    u8 pad370[0x10];
    void *manager;
    void (*callback)(struct Burst_09215 *);
    int w388, pad38C;
    float rate;
    int w394, index;
    short h39C;
    u8 pad39E[2];
} Burst_09215;

extern Sequence g_breath_sequence;
extern int g_target_count;
extern const P8MotCmd g_breath_motion_cmds[], g_last_breath_motion_cmds[];
extern u8 g_particle_mgr[];
extern Effect_09215 g_breath_start_particles[], g_hit_particles[];
extern Burst_09215 g_breath_projectiles[];
extern u8 g_projectile_sound_seqs[][64], g_effect_oef2_data[], g_projectile_sound_cmds[];
extern void effect_caster_face_target(int, int, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void particle_mgr_start(void *, void *, int, int, int, void (*)(Effect_09215 *), float);
extern void effect_target_get_pos(int, float *, int);
extern float effect_target_get_yaw(int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern void burst_breath_emit_sparks_cb(Burst_09215 *);
extern void particle_apply_damage(Effect_09215 *);
extern void **particle_mgr_get_shape_anim(void *, int);
extern void animated_trail_init(void *, void *, float *);
extern void particle_projectile_start(Burst_09215 *, int, float);

void ovl_09215_sequence(void)
{
    Sequence *state = &g_breath_sequence;
    int index, frames;
    float delta[4] __attribute__((aligned(16)));
    float distance;
    Effect_09215 *effect;
    Burst_09215 *burst;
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
        particle_mgr_start(g_particle_mgr, effect, 2, 0, 0, 0, 0.1f);
        effect_target_get_pos(-1, effect->pos, 2);
        effect->heading = effect_target_get_yaw(-1);
        effect->pos[1] += 11.0f;
        effect->rot[2] -= 17.0f;

        burst = &g_breath_projectiles[index];
        particle_mgr_start(g_particle_mgr, burst, 0, 0, 0, 0, 0.11f);
        effect_target_get_pos(-1, burst->effect.pos, 2);
        effect_target_get_pos(index, burst->target, 1);
        model = g_projectile_sound_seqs[index];
        effect_sound_seq_init(model, g_effect_oef2_data, g_projectile_sound_cmds);
        burst->effect.model = model;
        vec3_dir_to_pitch_yaw(&burst->effect.angle, burst->effect.pos, burst->target);
        burst->effect.angle = 0.0f;
        delta[2] = -17.0f;
        delta[0] = 0.0f;
        delta[1] = 0.0f;
        vec3_add_rotated_offset(&burst->effect.angle, burst->effect.pos, delta);
        burst->effect.pos[1] += 11.0f;
        burst->callback = burst_breath_emit_sparks_cb;
        burst->w394 = -1;
        burst->h39C = 1;
        burst->rate = 0.11f;
        burst->manager = g_particle_mgr;
        burst->w388 = 0;
        burst->index = index;
        animated_trail_init(burst->particle, *particle_mgr_get_shape_anim(g_particle_mgr, 0), burst->effect.pos);
        burst->duration = 56;
        burst->sizeZ = 0.8f;
        burst->mode = 16;
        burst->sizeX = 1.4f;
        burst->sizeY = 0.5f;
        particle_projectile_start(burst, 1, 6.0f);

        sceVu0SubVector(delta, burst->effect.pos, burst->target);
        VU0_LENGTH_XYZ_A3(distance, delta);
        frames = (int)(distance / 6.0f);
        if (frames >= 2)
            frames--;
        effect = &g_hit_particles[index];
        particle_mgr_start(g_particle_mgr, effect, 1, frames, 0, particle_apply_damage, 0.14f);
        effect_target_get_pos(index, effect->pos, 1);
        effect->heading = effect_target_get_yaw(index);
        effect->handle = effect_target_get_chr_id(index);
        state->phase = 0;
        break;
    }
}
