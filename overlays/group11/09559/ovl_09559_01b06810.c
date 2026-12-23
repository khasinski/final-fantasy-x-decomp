#include "scene_camera.h"

SceneCamera *func_01B02810(int);
void effect_camera_roll_set_lerp(SceneCamera *, float, float, int);

void scene_camera_set_roll_lerp_until(float a0, float a1, int a2)
{
    effect_camera_roll_set_lerp(func_01B02810(0), a0, a1, a2 - func_01B02810(0)->frame);
}
