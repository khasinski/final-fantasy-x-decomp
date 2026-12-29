#include "shared/camera/scene_camera.h"

SceneCamera *scene_camera_get_slot(int);

void scene_camera_frame_reset(void)
{
    scene_camera_get_slot(0)->frame = 0;
}
