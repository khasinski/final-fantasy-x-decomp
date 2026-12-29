#include "common.h"
#include "shared/math/vector_ops.h"
#include "scene.h"

extern float vec3_distance(void *, float *);

void energy_rain_plan_approach(void) {
    float dest_pos[4];
    float offset[4];
    float rot[4];
    EnergyRainWork *w = g_scene_work;
    float d;
    s32 n;

    effect_target_get_pos(w->target, dest_pos, 0);
    rot[0] = 0.0f;
    rot[1] = w->yaw;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = effect_target_get_width(w->target) + 20.0f;
    offset[3] = 1.0f;
    vec3_add_rotated_offset(rot, dest_pos, offset);

    dest_pos[1] = w->origin.f[1];
    d = vec3_distance(&w->origin, dest_pos);
    copy_vec(&w->approachEnd, dest_pos);

    n = (s32)(d / 3.0f);
    w->approachFrames = n;
    if (n < 9) {
        w->approachFrames = 9;
    }
    w->approachDuration = w->approachFrames;
}
