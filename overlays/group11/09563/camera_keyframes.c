#include "event_particles.h"

extern void scene_camera_set_eye_table_until(CameraPoint *, int, int);
extern void scene_camera_set_ref_table_until(CameraPoint *, int, int);
extern void scene_camera_set_depth_lerp_until(float, float, int);
extern void scene_camera_set_eye_table_eased_until(CameraPoint *, float *, int, int);
extern void scene_camera_set_ref_table_eased_until(CameraPoint *, float *, int, int);
extern void scene_camera_set_depth_table_eased_until(float *, float *, int, int);
extern void scene_camera_set_roll_lerp_until(float, float, int);

int scene_camera_apply_keyframe(CameraKeyframe *key)
{
    if (key->ease == 0) {
        scene_camera_set_eye_table_until(key->eyePoints, key->eyeCount, key->endFrame);
        scene_camera_set_ref_table_until(key->refPoints, key->refCount, key->endFrame);
        scene_camera_set_depth_lerp_until(key->depth[0], key->depth[1], key->endFrame);
    } else {
        scene_camera_set_eye_table_eased_until(key->eyePoints, key->ease, key->eyeCount, key->endFrame);
        scene_camera_set_ref_table_eased_until(key->refPoints, key->ease, key->refCount, key->endFrame);
        scene_camera_set_depth_table_eased_until(key->depth, key->ease, 2, key->endFrame);
    }
    scene_camera_set_roll_lerp_until(key->roll[0], key->roll[1], key->endFrame);
    NO_RESULT;
}
