#include "shared/particle/model_particle_scene.h"
#include "shared/battle/resident_api.h"
#include "packet_state.h"

extern ParticleScene9649 *g_scene_work;
extern ParticleObjectConfig g_targets;
extern void hellfire_targets_lift_task(P8Task *);

extern void effect_target_get_pos(s32, float *, s32);
extern float vec3_distance(float *, float *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern float effect_target_get_yaw(s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void hellfire_targets_lift_start(void) {
    float position[4];
    float angles[4];
    ParticleScene9649 *scene = g_scene_work;
    ParticleTarget *target = scene->targets;
    ParticleTarget *first = target;
    s32 count = g_targets.count;
    float maxDistance = 0.0f;
    s32 i;
    P8Task *obj;

    for (i = 0; i < count; i++) {
        float dist, angle, speed;

        target->motion.done = 1;
        effect_target_get_pos(i, position, 0);
        effect_target_get_ground_y(i);
        target->position[1] = position[1];
        op_random(5.0f);
        target->position[1] = op_random(5.0f) + -130.0f + position[1];
        position[1] = scene->ground[1];
        dist = vec3_distance(position, scene->ground);
        if (maxDistance < dist) {
            maxDistance = dist;
        }
        target->startRadius = dist;
        target->endRadius = dist;
        vec3_dir_to_pitch_yaw(angles, scene->ground, position);

        angle = angles[1];
        speed = 0.034906585f;
        target->velocity[0] = 0;
        target->velocity[1] = 0;
        target->velocity[2] = 0;
        target->velocity[3] = 0;
        target->acceleration[0] = 0;
        target->acceleration[1] = 0;
        target->acceleration[2] = 0;
        target->acceleration[3] = 0;
        target->rotation[0] = 0;
        target->angle = angle;
        target->angularVelocity = speed;

        {
            float yaw = effect_target_get_yaw(i);
            target->rotation[1] = yaw;
            target->rotation[2] = 0;
            target->rotation[3] = 0;
            target->scale[0] = 0.75f;
            target->scale[1] = 0.75f;
            target->scale[2] = 0.75f;
            target->remaining = 0;
            target->delay = 0;
            target->slowRotation = 1;
            target->mode = 1;
            target->finished = 0;
            effect_target_set_org_mtx(i, target->matrix);
        }

        target++;
        effect_target_play_foot_se(i, 0);
    }

    if (35.0f < maxDistance) {
        target = first;
        maxDistance = 35.0f / maxDistance;
        for (i = 0; i < g_targets.count; i++) {
            target->endRadius *= maxDistance;
            target++;
        }
    }

    obj = effect_task_alloc(hellfire_targets_lift_task);
    effect_task_enqueue(obj);
    scene->targetTask = obj;
}
