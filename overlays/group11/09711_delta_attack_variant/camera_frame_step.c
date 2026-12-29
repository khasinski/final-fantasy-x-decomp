#include "shared/camera/scene_camera.h"

SceneCamera *scene_camera_get_slot(int);

int scene_camera_frame_inc(void)
{
    return scene_camera_get_slot(0)->frame++;
}
