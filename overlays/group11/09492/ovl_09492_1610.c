#include "scene.h"
#include "target_geometry.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

extern void slice_dice_select_preset_waypoint(TargetMotion_09492 *);
extern float effect_target_get_width(int);

static __inline__ float target_clearance(int targetId)
{
    return effect_target_get_width(targetId) + 7.0f;
}

/* Sets the way to the next target: beside it (`approach`), then on behind it (`destination`). */
void slice_dice_compute_dash_path(TargetMotion_09492 *motion)
{
    float pivot[4];
    float target[4];
    float position[4];
    float nextTarget[4];
    float rotation[4];
    float nextRotation[4];
    float offset[4];
    float center[4];
    float intersection[4];
    int targetId;
    int through;
    float dist;

    if (motion->preset != -1) {
        slice_dice_select_preset_waypoint(motion);
        return;
    }

    if (motion->next >= motion->count) {
        targetId = motion->targets[motion->next - 1];
    } else {
        targetId = motion->targets[motion->next];
    }

    MMI_COPY_VEC_A3(pivot, motion->pivot);
    effect_target_get_pos(targetId, target, 0);
    vec3_dir_to_pitch_yaw(rotation, pivot, target);
    rotation[0] = 0.0f;
    rotation[2] = 0.0f;

    if (motion->next + 1 < motion->count) {
        int next = motion->targets[motion->next + 1];

        if (targetId != next) {
            double diff;

            effect_target_get_pos(next, nextTarget, 0);
            vec3_dir_to_pitch_yaw(nextRotation, pivot, nextTarget);
            nextRotation[1] = angle_unwrap_signed(rotation[1], nextRotation[1]);
            diff = nextRotation[1] - rotation[1];
            if (diff < 0.0) {
                diff = -diff;
            }
            if (diff < 0.3490658700466156) {
                if (rotation[1] <= nextRotation[1]) {
                    motion->side = 0;
                } else {
                    motion->side = 1;
                }
            } else {
                if (rotation[1] <= nextRotation[1]) {
                    motion->side = 1;
                } else {
                    motion->side = 0;
                }
            }
        } else if (motion->next == 0) {
            if ((MsRnd() & 1) == 0) {
                motion->side = 1;
            } else {
                motion->side = 0;
            }
        }
    } else if (motion->next == 0) {
        if ((MsRnd() & 1) == 0) {
            motion->side = 1;
        } else {
            motion->side = 0;
        }
    }

    MMI_COPY_VEC_A3(position, target);
    {
        float side = target_clearance(targetId);

        if (motion->side != 0) {
            side = -side;
            offset[0] = side;
        } else {
            offset[0] = side;
        }
        offset[1] = 0.0f;
        offset[2] = 0.0f;
        offset[3] = 1.0f;
    }
    vec3_add_rotated_offset(rotation, position, offset);

    through = 0;
    effect_get_map_center(center);
    if (motion->limitRadius == 1 && vec3_distance_xz(center, position) > 100.0f) {
        MMI_COPY_VEC_A3(position, target);
        {
            float side = target_clearance(targetId);

            if (motion->side == 0) {
                side = -side;
                offset[0] = side;
            } else {
                offset[0] = side;
            }
            offset[1] = 0.0f;
            offset[2] = 0.0f;
            offset[3] = 1.0f;
        }
        vec3_add_rotated_offset(rotation, position, offset);
        if (vec3_distance_xz(center, position) > 100.0f) {
            MMI_COPY_VEC_A3(position, target);
            offset[0] = 0.0f;
            offset[1] = 0.0f;
            offset[2] = target_clearance(targetId);
            offset[3] = 1.0f;
            vec3_add_rotated_offset(rotation, position, offset);
            dist = vec3_distance_xz(center, position);
            if (dist > 100.0f) {
                slice_dice_uw_intersect_arena(intersection, pivot, position);
                position[0] = intersection[0];
                position[2] = intersection[2];
                offset[0] = 0.0f;
                offset[1] = 0.0f;
                offset[2] = 10.0f;
                offset[3] = 1.0f;
                vec3_add_rotated_offset(rotation, position, offset);
            } else if (dist > 90.0f) {
                offset[0] = 0.0f;
                offset[1] = 0.0f;
                offset[2] = 10.0f;
                offset[3] = 1.0f;
                vec3_add_rotated_offset(rotation, position, offset);
            }
            through = 1;
        } else if (motion->side == 0) {
            motion->side = 1;
        } else {
            motion->side = 0;
        }
    }

    MMI_COPY_VEC_A3(motion->approach, position);
    if (through == 0) {
        vec3_dir_to_pitch_yaw(rotation, pivot, position);
        rotation[0] = 0.0f;
        rotation[2] = 0.0f;
        offset[0] = 0.0f;
        offset[1] = 0.0f;
        offset[2] = -32.0f;
        offset[3] = 1.0f;
        vec3_add_rotated_offset(rotation, position, offset);
        MMI_COPY_VEC_A3(motion->destination, position);
        if (motion->limitRadius == 1) {
            dist = vec3_distance_xz(center, position);
            if (dist > 100.0f) {
                slice_dice_uw_intersect_arena(intersection, pivot, position);
                motion->destination[0] = intersection[0];
                motion->destination[2] = intersection[2];
                offset[0] = 0.0f;
                offset[1] = 0.0f;
                offset[2] = 10.0f;
                offset[3] = 1.0f;
                vec3_add_rotated_offset(rotation, motion->destination, offset);
            } else if (dist > 90.0f) {
                offset[0] = 0.0f;
                offset[1] = 0.0f;
                offset[2] = 10.0f;
                offset[3] = 1.0f;
                vec3_add_rotated_offset(rotation, motion->destination, offset);
            }
        }
    } else {
        MMI_COPY_VEC_A3(motion->destination, position);
    }

    motion->initialRotation[0] = 0.0f;
    motion->initialRotation[1] = effect_target_get_yaw(-1);
    motion->initialRotation[2] = 0.0f;
    motion->initialRotation[3] = 0.0f;
    MMI_COPY_VEC_A3(motion->targetRotation, rotation);
}
