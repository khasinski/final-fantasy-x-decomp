#include "common.h"

extern void scene_camera_set_eye_table_until(int, int, int);
extern void scene_camera_set_ref_table_until(int, int, int);
extern void scene_camera_set_depth_lerp_until(float, float, int);
extern void scene_camera_set_eye_table_eased_until(int, int, int, int);
extern void scene_camera_set_ref_table_eased_until(int, int, int, int);
extern void scene_camera_set_depth_table_eased_until(void *, int, int, int);
extern void scene_camera_set_roll_lerp_until(float, float, int);

int scene_camera_apply_keyframe(u8 *s0)
{
    if (*(int *)(s0 + 0x10) == 0) {
        scene_camera_set_eye_table_until(*(int *)(s0 + 0x0), *(int *)(s0 + 0x4), *(int *)(s0 + 0x28));
        scene_camera_set_ref_table_until(*(int *)(s0 + 0x8), *(int *)(s0 + 0xC), *(int *)(s0 + 0x28));
        scene_camera_set_depth_lerp_until(*(float *)(s0 + 0x14), *(float *)(s0 + 0x18), *(int *)(s0 + 0x28));
    } else {
        scene_camera_set_eye_table_eased_until(*(int *)(s0 + 0x0), *(int *)(s0 + 0x10), *(int *)(s0 + 0x4), *(int *)(s0 + 0x28));
        scene_camera_set_ref_table_eased_until(*(int *)(s0 + 0x8), *(int *)(s0 + 0x10), *(int *)(s0 + 0xC), *(int *)(s0 + 0x28));
        scene_camera_set_depth_table_eased_until(s0 + 0x14, *(int *)(s0 + 0x10), 2, *(int *)(s0 + 0x28));
    }
    scene_camera_set_roll_lerp_until(*(float *)(s0 + 0x1C), *(float *)(s0 + 0x20), *(int *)(s0 + 0x28));
    NO_RESULT;
}
