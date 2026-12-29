#include "shared/math/vector_ops.h"
#include "shared/particle/model_particle_scene.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"

extern ParticleScene9351 *g_scene_work;
extern P8Targets g_targets;
extern void hellfire_targets_lift_task(P8Task *);


void hellfire_targets_lift_start(void)
{
    float v00[4];
    float v10[4];
    ParticleScene9351 *g = g_scene_work;
    ParticleTarget *e = g->targets;
    s32 n = g_targets.count;
    float max_dist = 0.0f;
    s32 i;
    P8Task *t;

    for (i = 0; i < n; i++, e++) {
        float h;
        float r;
        float v;
        float dist;

        e->motion.done = 1;
        effect_target_get_pos(i, v00, 0);
        h = effect_target_get_ground_y(i);
        e->position[1] = v00[1];
        r = op_random(5.0f);
        v = (r + 130.0f + (v00[1] - h)) / 59.0f;
        v00[1] = g->ground[1];
        dist = vec3_distance(v00, g->ground);
        if (dist > max_dist) {
            max_dist = dist;
        }
        e->startRadius = dist;
        e->endRadius = dist;
        vec3_dir_to_pitch_yaw(v10, g->ground, v00);
        e->angle = v10[1];
        e->angularVelocity = 0.034906585f;
        e->velocity[0] = 0.0f;
        e->velocity[1] = v * -2.0f;
        e->velocity[2] = 0.0f;
        e->velocity[3] = 0.0f;
        e->acceleration[0] = 0.0f;
        e->acceleration[1] = (v + v) / 59.0f;
        e->acceleration[2] = 0.0f;
        e->acceleration[3] = 0.0f;
        e->rotation[0] = 0.0f;
        e->rotation[1] = effect_target_get_yaw(i);
        e->rotation[2] = 0.0f;
        e->rotation[3] = 0.0f;
        e->scale[0] = 1.0f;
        e->scale[1] = 1.0f;
        e->scale[2] = 1.0f;
        e->remaining = 0x3C;
        e->delay = 8;
        e->slowRotation = 0;
        e->mode = 1;
        e->finished = 0;
        effect_target_set_org_mtx(i, (float (*)[4])e->matrix);
        effect_target_play_foot_se(i, 0);
    }

    if (max_dist > 35.0f) {
        e = g->targets;
        max_dist = 35.0f / max_dist;
        for (i = 0; i < g_targets.count; i++, e++) {
            e->endRadius *= max_dist;
        }
    }

    t = effect_task_alloc(hellfire_targets_lift_task);
    effect_task_enqueue(t);
    g->targetTask = t;
}

void hellfire_ifrit_charge_pose(void)
{
    float m00[4][4];
    float v40[4];
    ParticleScene9351 *g = g_scene_work;

    vec3_dir_to_pitch_yaw(g->facing, g->offsetPoint, g->origin);
    g->facing[0] = -0.41887903f;
    g->facing[1] = g->heading;
    g->facing[2] = 0.0f;
    effect_target_make_scale_rot_mtx(-1, g->transform, g->facing);
    copy_vec(g->transform[3], g->offsetPoint);
    v40[0] = 0.0f;
    v40[1] = 0.0f;
    v40[2] = 120.0f;
    v40[3] = 1.0f;
    sceVu0UnitMatrix(m00);
    mtx_rot_zxy(m00, g->facing);
    sceVu0ApplyMatrix(v40, m00, v40);
    sceVu0AddVector(g->launchPoint, g->offsetPoint, v40);
    g->launchPoint[3] = 1.0f;
    g->transform[3][1] -= 110.0f;
    g->velocity[0] = 0.0f;
    g->velocity[1] = 0.5f;
    g->velocity[2] = 0.0f;
    g->velocity[3] = 0.0f;
    g->acceleration[0] = 0.0f;
    g->acceleration[1] = 0.01f;
    g->acceleration[2] = 0.0f;
    g->acceleration[3] = 0.0f;
    Sg_Blur(0x28);
}

void hellfire_get_mouth_fireball_pos(float *pos)
{
    float offset[4];
    ParticleScene9351 *scene = g_scene_work;

    effect_target_get_bone_pos(-1, 0x5C, 0, pos);
    offset[0] = 0.0f;
    offset[1] = -2.0f;
    offset[2] = -2.0f;
    vec3_add_rotated_offset(scene->facing, pos, offset);
}

void hellfire_mouth_charge_update(ParticleModel *fireball)
{
    if (fireball->frame < 0x3B) {
        hellfire_get_mouth_fireball_pos(fireball->position);
    } else {
        fireball->update = 0;
    }
}
