/* Overlay 09559: rank 89 wrappers around control track/ramp setters (0x01B064E8..0x01B06810). */
#include "scene_camera.h"

SceneCamera *func_01B02810(int);
void effect_camera_track_set_table(SceneCamera *, int, CameraPoint *, int, int);
void effect_camera_track_set_table_eased(SceneCamera *, int, CameraPoint *, float *, int, int);
void effect_camera_depth_set_lerp(SceneCamera *, float, float, int);
void effect_camera_depth_set_table(SceneCamera *, float *, int, int);
void effect_camera_depth_set_table_eased(SceneCamera *, float *, float *, int, int);

void scene_camera_set_eye_table_until(CameraPoint *a0, int a1, int a2) {
    effect_camera_track_set_table(func_01B02810(0), 0, a0, a1, a2 - func_01B02810(0)->frame);
}

void scene_camera_set_eye_table_eased_until(CameraPoint *a0, float *a1, int a2, int a3) {
    effect_camera_track_set_table_eased(func_01B02810(0), 0, a0, a1, a2, a3 - func_01B02810(0)->frame);
}

void scene_camera_set_ref_table_until(CameraPoint *a0, int a1, int a2) {
    effect_camera_track_set_table(func_01B02810(0), 1, a0, a1, a2 - func_01B02810(0)->frame);
}

void scene_camera_set_ref_table_eased_until(CameraPoint *a0, float *a1, int a2, int a3) {
    effect_camera_track_set_table_eased(func_01B02810(0), 1, a0, a1, a2, a3 - func_01B02810(0)->frame);
}

void scene_camera_set_depth_table_until(float *a0, int a1, int a2) {
    effect_camera_depth_set_table(func_01B02810(0), a0, a1, a2 - func_01B02810(0)->frame);
}

void scene_camera_set_depth_table_eased_until(float *a0, float *a1, int a2, int a3) {
    effect_camera_depth_set_table_eased(func_01B02810(0), a0, a1, a2, a3 - func_01B02810(0)->frame);
}

void scene_camera_set_depth_lerp_until(float a0, float a1, int a2) {
    effect_camera_depth_set_lerp(func_01B02810(0), a0, a1, a2 - func_01B02810(0)->frame);
}
