#include "scene.h"

extern float D_01B004C0[][4];
extern float D_01B004F0[][4];
extern float D_01B00520[][4];
extern float D_01B00530[][4];

void slice_dice_select_preset_waypoint(TargetMotion_09492 *motion)
{
    float pivot[4];
    float point[4];
    float middle[4];
    float rotation[4];
    float firstPos[4];
    float lastPos[4];
    float *first;
    float *last;

    if (motion->preset != -2) {
        first = D_01B004C0[motion->preset];
        last = D_01B004F0[motion->preset];
    } else {
        first = D_01B00520[motion->alternate];
        last = D_01B00530[motion->alternate];
        rotation[0] = 0.0f;
        rotation[1] = effect_target_get_yaw(0);
        rotation[2] = 0.0f;
        rotation[3] = 0.0f;
        effect_target_get_pos(0, firstPos, 0);
        vec3_add_rotated_offset(rotation, firstPos, first);
        first = firstPos;
        effect_target_get_pos(0, lastPos, 0);
        vec3_add_rotated_offset(rotation, lastPos, last);
        last = lastPos;
    }

    if (motion->alternateSide != 0 && (motion->next & 1) == 0) {
        copy_vec4_a3(point, last);
    } else {
        copy_vec4_a3(point, first);
    }

    copy_vec4_a3(pivot, motion->pivot);
    point[3] = 1.0f;
    vec3_dir_to_pitch_yaw(rotation, pivot, point);
    rotation[0] = 0.0f;
    rotation[2] = 0.0f;
    middle[0] = first[0] + (last[0] - first[0]) * 0.5f;
    middle[1] = first[1] + (last[1] - first[1]) * 0.5f;
    middle[2] = first[2] + (last[2] - first[2]) * 0.5f;
    middle[3] = 1.0f;
    copy_vec4_a3(motion->approach, middle);
    copy_vec4_a3(motion->destination, point);

    motion->initialRotation[0] = 0.0f;
    motion->initialRotation[1] = effect_target_get_yaw(-1);
    motion->initialRotation[2] = 0.0f;
    motion->initialRotation[3] = 0.0f;
    copy_vec4_a3(motion->targetRotation, rotation);

    effect_target_get_pos(0, point, 0);
    vec3_dir_to_pitch_yaw(rotation, pivot, point);
    if (motion->targetRotation[1] <= angle_unwrap_signed(motion->targetRotation[1], rotation[1])) {
        motion->side = 0;
    } else {
        motion->side = 1;
    }
}
