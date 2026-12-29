#include "target_motion.h"

extern float g_scene_dash_waypoints[][4];
extern float g_target_dash_waypoints[][4];

void slice_dice_select_preset_waypoint(TargetMotion_09435 *motion)
{
    float v0[4];
    float v1[4];
    float v2[4];
    float v3[4];
    float v4[4];
    float *p0;

    if (motion->preset != -2) {
        p0 = g_scene_dash_waypoints[motion->preset];
    } else {
        p0 = g_target_dash_waypoints[motion->alternate];
        v3[0] = 0.0f;
        v3[1] = effect_target_get_yaw(0);
        v3[2] = 0.0f;
        v3[3] = 0.0f;
        effect_target_get_pos(0, v0, 0);
        v1[0] = p0[0];
        v1[1] = 0.0f;
        v1[2] = p0[1];
        v1[3] = 1.0f;
        vec3_add_rotated_offset(v3, v0, v1);
        v4[0] = v0[0];
        v4[1] = v0[2];
        effect_target_get_pos(0, v0, 0);
        v1[0] = p0[2];
        v1[1] = 0.0f;
        v1[2] = p0[3];
        v1[3] = 1.0f;
        vec3_add_rotated_offset(v3, v0, v1);
        v4[2] = v0[0];
        v4[3] = v0[2];
        p0 = v4;
    }

    if (motion->alternateSide != 0 && (motion->next & 1) == 0) {
        v1[0] = p0[2];
        v1[2] = p0[3];
    } else {
        v1[0] = p0[0];
        v1[2] = p0[1];
    }

    MMI_COPY_VEC_A3(v0, motion->pivot);
    v1[1] = v0[1];
    v1[3] = 1.0f;
    vec3_dir_to_pitch_yaw(v3, v0, v1);
    v3[0] = 0.0f;
    v3[2] = 0.0f;
    v2[0] = p0[0] + (p0[2] - p0[0]) * 0.5f;
    v2[1] = v0[1];
    v2[2] = p0[1] + (p0[3] - p0[1]) * 0.5f;
    v2[3] = 1.0f;
    MMI_COPY_VEC_A3(motion->approach, v2);
    MMI_COPY_VEC_A3(motion->destination, v1);

    motion->initialRotation[0] = 0.0f;
    motion->initialRotation[1] = effect_target_get_yaw(-1);
    {
        float *p730 = motion->targetRotation;
        motion->initialRotation[2] = 0.0f;
        motion->initialRotation[3] = 0.0f;
        MMI_COPY_VEC_A3(p730, v3);
    }

    effect_target_get_pos(0, v1, 0);
    vec3_dir_to_pitch_yaw(v3, v0, v1);
    if (motion->targetRotation[1] <= angle_unwrap_signed(motion->targetRotation[1], v3[1])) {
        motion->side = 0;
    } else {
        motion->side = 1;
    }
}
