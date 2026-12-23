#include "scene_camera.h"

SceneCamera *scene_camera_get_slot(int);
void effect_camera_roll_set_lerp(SceneCamera *, float, float, int);

void scene_camera_set_roll_lerp_until(float a0, float a1, int a2)
{
    effect_camera_roll_set_lerp(scene_camera_get_slot(0), a0, a1, a2 - scene_camera_get_slot(0)->frame);
}
