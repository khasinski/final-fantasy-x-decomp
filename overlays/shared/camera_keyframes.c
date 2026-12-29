/* Overlay 09559: rank 512 camera keyframe setter (0x01B06878..0x01B06918). */
#include "camera_script.h"

void scene_camera_set_eye_table_until(CameraPoint *, int, int);
void scene_camera_set_eye_table_eased_until(CameraPoint *, float *, int, int);
void scene_camera_set_ref_table_until(CameraPoint *, int, int);
void scene_camera_set_ref_table_eased_until(CameraPoint *, float *, int, int);
void scene_camera_set_depth_table_eased_until(float *, float *, int, int);
void scene_camera_set_depth_lerp_until(float, float, int);
void scene_camera_set_roll_lerp_until(float, float, int);

int scene_camera_apply_keyframe(CameraKeyframe *key) {
    if (key->curve == 0) {
        scene_camera_set_eye_table_until(key->eyePoints, key->eyeCount, key->endFrame);
        scene_camera_set_ref_table_until(key->refPoints, key->refCount, key->endFrame);
        scene_camera_set_depth_lerp_until(key->depth[0], key->depth[1], key->endFrame);
    } else {
        scene_camera_set_eye_table_eased_until(key->eyePoints, key->curve, key->eyeCount, key->endFrame);
        scene_camera_set_ref_table_eased_until(key->refPoints, key->curve, key->refCount, key->endFrame);
        scene_camera_set_depth_table_eased_until(key->depth, key->curve, 2, key->endFrame);
    }
    scene_camera_set_roll_lerp_until(key->roll[0], key->roll[1], key->endFrame);
    NO_RESULT;
}
