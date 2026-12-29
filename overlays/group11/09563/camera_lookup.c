#include "shared/camera/scene_camera.h"

extern int g_active_camera_index;
extern SceneCamera g_scene_cameras[];

int effect_camera_get_active_index(void)
{
    return g_active_camera_index;
}

SceneCamera *scene_camera_get_slot(int i)
{
    if (i == -1) {
        i = g_active_camera_index;
    }
    return &g_scene_cameras[i];
}
