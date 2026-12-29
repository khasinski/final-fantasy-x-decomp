#include "shared/camera/scene_camera.h"

SceneCamera *scene_camera_get_slot(int);

int scene_camera_frame_get(void)
{
    return scene_camera_get_slot(0)->frame;
}
