#include "haze.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
#include "shared/math/effect_interpolation.h"
typedef float Vec4[4] __attribute__((aligned(16)));

extern void karma_trail_update_task(P8Task *);
extern P8PObj g_hit_particle;
extern u8 g_hit_sound_cmds[];

void seeded_trail_init(SeededTrail *, ShapeAnimation *);
void sceVu0InterVectorXYZ(float *, float *, float *, float);

void karma_spawn_trails_task(P8Task *task) {
    float mat[16];
    Vec4 angles;
    Vec4 offset;
    HazeScene *scene = g_scene_work;
    HazeParticle *hazeParticle;
    ShapeAnimation *tex;
    float lowest;

    scene->spawnDelay--;
    if (scene->spawnDelay > 0) {
        return;
    }

    scene->pending--;
    tex = op_oef2_a_get(&g_effect_oef2_data, 9, 1);
    hazeParticle = &scene->particles[scene->pending];
    {
        SeededTrail *trail = &hazeParticle->trail;
        seeded_trail_init(trail, tex);
        trail->steps = 16;
        trail->spacing = 1.5f;
        trail->endScale = 0.7f;
    }
    karma_trail_anchor_bone24_cb(hazeParticle);

    effect_target_get_pos(0, hazeParticle->control[3].f, 1);
    hazeParticle->control[3].f[1] += op_random(5.0f);

    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = op_random_p(2.0f) + 1.0f;
    offset[3] = 1.0f;
    sceVu0UnitMatrix(mat);

    sceVu0RotMatrixY(mat, mat, wrapped_angle(scene->yaw + op_random(1.41371667f)));
    sceVu0ApplyMatrix(offset, mat, offset);

    hazeParticle->control[3].f[0] += offset[0];
    hazeParticle->control[3].f[2] += offset[2];

    lowest = effect_target_get_ground_y(0) + 5.0f;
    vec3_dir_to_pitch_yaw(angles, hazeParticle->control[0].f, hazeParticle->control[3].f);

    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixZ(mat, mat, op_random(1.5707964f));
    sceVu0RotMatrixY(mat, mat, angles[1]);

    offset[0] = 0.0f;
    offset[1] = op_random(40.0f);
    offset[2] = 0.0f;
    offset[3] = 1.0f;
    sceVu0ApplyMatrix(offset, mat, offset);

    sceVu0InterVectorXYZ(hazeParticle->control[1].f, hazeParticle->control[0].f, hazeParticle->control[3].f, 0.33f);
    VU0_ADD_XYZ_INPLACE(hazeParticle->control[1].f, offset);
    hazeParticle->control[1].f[3] = 1.0f;
    if (hazeParticle->control[1].f[1] > lowest) {
        hazeParticle->control[1].f[1] = lowest;
    }

    sceVu0InterVectorXYZ(hazeParticle->control[2].f, hazeParticle->control[0].f, hazeParticle->control[3].f, 0.66f);
    offset[0] = -offset[0];
    offset[1] = -offset[1];
    offset[2] = -offset[2];
    VU0_ADD_XYZ_INPLACE(hazeParticle->control[2].f, offset);
    hazeParticle->control[2].f[3] = 1.0f;
    if (hazeParticle->control[2].f[1] > lowest) {
        hazeParticle->control[2].f[1] = lowest;
    }

    hazeParticle->remaining = 30;
    hazeParticle->unk3C4 = 0;
    {
        P8Task *t = effect_task_alloc(karma_trail_update_task);
        t->arg.value = scene->pending;
        effect_task_enqueue(t);
    }

    scene->spawnDelay = (rand() % 6) + 1;
    if (scene->pending <= 0) {
        P8PObj *particle = &g_hit_particle;
        u8 *hitSound;
        float *endFade;
        particle_mgr_start(&g_particle_mgr, particle, 1, 0.18f, 0x23, 0, effect_apply_damage_all);
        hitSound = scene->attachment;
        endFade = scene->fades[1].start;
        effect_target_get_pos(0, particle->trans.f, 0);
        particle->trans.f[1] -= 3.0f;
        particle->rot.v.y = scene->yaw;
        effect_sound_seq_init(hitSound, &g_effect_oef2_data, g_hit_sound_cmds);
        particle->attachment = hitSound;
        effect_screen_fade_gray_start(&scene->fades[1], 0.5f, 1.0f, 16, 60);
        scene->finished = 1;
        scene->fades[1].start[0] = 0.7f;
        endFade[2] = 0.7f;
        effect_task_free(task);
    }
}
