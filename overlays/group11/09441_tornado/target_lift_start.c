#include "scene.h"
#include "shared/battle/resident_api.h"
#include "effect_runtime.h"


extern float effect_target_get_ground_y(s32);
extern float vec3_distance(float *, void *);

void tornado_targets_lift_start(void) {
    float pos[4];
    float angles[4];
    SceneWork_09441 *base = g_scene;
    s32 count = g_target_count;
    TargetMotion_09441 *p = base->motion;
    s32 i;
    P8Task *t;

    for (i = 0; i < count; i++, p++) {
        float h;
        float dy;
        float vel;

        effect_target_get_pos(i, pos, 0);
        h = effect_target_get_ground_y(i);
        p->position[1] = pos[1];
        dy = (op_random(5.0f) + 300.0f + (pos[1] - h)) / 499.0f;
        pos[1] = base->center[1];
        p->startRadius = vec3_distance(pos, base->center);
        p->endRadius = 80.0f;
        vec3_dir_to_pitch_yaw(angles, base->center, pos);

        p->angle = angles[1];
        p->angularVelocity = 0.0f;
        p->angularAcceleration = -0.006283186f;
        p->velocity[0] = 0.0f;
        p->velocity[1] = dy * -2.0f;
        p->velocity[2] = 0.0f;
        p->velocity[3] = 0.0f;
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = (dy + dy) / 499.0f;
        p->acceleration[2] = 0.0f;
        p->acceleration[3] = 0.0f;
        p->rotation[0] = 0.0f;
        p->rotation[1] = effect_target_get_yaw(i);
        p->rotation[2] = 0.0f;
        p->rotation[3] = 0.0f;
        p->scale[0] = 1.0f;
        p->scale[1] = 1.0f;
        p->scale[2] = 1.0f;
        p->frames = 500;
        p->delay = 0;

        if (effect_target_can_jump(i) == 1) {
            effect_target_set_org_mtx(i, p->matrix);
            effect_target_set_shadow(i, 0);
            effect_target_play_foot_se(i, 0);
        }
    }

    t = effect_task_alloc(tornado_targets_lift_task);
    t->group = 1;
    effect_task_enqueue(t);
    base->motionTask = t;
}
