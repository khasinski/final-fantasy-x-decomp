#include "shared/camera/scene_camera.h"

SceneCamera *scene_camera_get_slot(int);
void effect_camera_roll_set_lerp(SceneCamera *, float, float, int);

void scene_camera_set_roll_lerp_until(float from, float to, int end_frame)
{
    effect_camera_roll_set_lerp(scene_camera_get_slot(0), from, to, end_frame - scene_camera_get_slot(0)->frame);
}
