#include "common.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "scene.h"

extern void *effect_target_get_handle(int);
extern void effect_targets_get_center_pos(void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern float vec3_distance(void *, void *);

void energy_rain_uw_plan_swim_back(void)
{
    float position[4];
    float offset[4];
    float rotation[4];
    EnergyRainWork *w = g_scene_work;
    int frames;

    copy_vec(position, &w->origin);
    rotation[0] = 0.0f;
    rotation[1] = w->yaw;
    rotation[2] = 0.0f;
    rotation[3] = 0.0f;
    offset[0] = 0.0f;
    offset[1] = -10.0f;
    offset[2] = 30.0f;
    offset[3] = 1.0f;
    vec3_add_rotated_offset(rotation, position, offset);
    w->swimRotation.f[1] = w->yaw;
    vec3_distance(&w->casterPosition, position);
    frames = 60;
    copy_vec(&w->swimPosition, position);
    w->swimFrames = frames;
    w->swimDuration = frames;
    effect_targets_get_center_pos(&w->targetCenter);
    vec3_dir_to_pitch_yaw(&w->swimRotation, position, &w->targetCenter);
    w->afterimage = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}
