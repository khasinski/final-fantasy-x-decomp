#include "shared/camera/scene_camera.h"

SceneCamera *scene_camera_get_slot(int);

void scene_camera_frame_reset(void)
{
    scene_camera_get_slot(0)->frame = 0;
}

int scene_camera_frame_inc(void)
{
    return scene_camera_get_slot(0)->frame++;
}

int scene_camera_frame_get(void)
{
    return scene_camera_get_slot(0)->frame;
}
