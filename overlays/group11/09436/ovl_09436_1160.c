#include "common.h"
#include "scene.h"

extern float vec3_distance(void *, float *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);

void energy_rain_find_closest_target(void) {
    float target_pos[4];
    float caster_pos[4];
    float dir_ang[4];
    EnergyRainWork *w = g_scene_work;
    float best = 10000.0f;
    s32 best_idx = 0;
    s32 i;

    for (i = 0; i < g_targets.count; i++) {
        float d;
        effect_target_get_pos(i, target_pos, 0);
        d = vec3_distance(&w->origin, target_pos);
        if (d < best) {
            best = d;
            best_idx = i;
        }
    }

    effect_target_get_pos(-1, caster_pos, 0);
    effect_target_get_pos(best_idx, target_pos, 0);
    vec3_dir_to_pitch_yaw(dir_ang, caster_pos, target_pos);
    w->target = best_idx;
    w->yaw = dir_ang[1];
}
