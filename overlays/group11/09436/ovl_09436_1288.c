#include "common.h"
#include "vector_ops.h"
#include "scene.h"

extern float vec3_distance(void *, float *);

void energy_rain_plan_approach(void) {
    float v0[4];
    float v1[4];
    float v2[4];
    EnergyRainWork *w = g_scene_work;
    float d;
    s32 n;

    effect_target_get_pos(w->target, v0, 0);
    v2[0] = 0.0f;
    v2[1] = w->yaw;
    v2[2] = 0.0f;
    v2[3] = 0.0f;
    v1[0] = 0.0f;
    v1[1] = 0.0f;
    v1[2] = effect_target_get_width(w->target) + 20.0f;
    v1[3] = 1.0f;
    vec3_add_rotated_offset(v2, v0, v1);

    v0[1] = w->origin.f[1];
    d = vec3_distance(&w->origin, v0);
    copy_vec(&w->approachEnd, v0);

    n = (s32)(d / 3.0f);
    w->approachFrames = n;
    if (n < 9) {
        w->approachFrames = 9;
    }
    w->approachDuration = w->approachFrames;
}
