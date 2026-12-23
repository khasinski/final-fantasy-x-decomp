#include "scene_camera.h"

extern int D_01B0B9E0;
extern SceneCamera D_01B0B9F0[];

SceneCamera *scene_camera_get_slot(int i)
{
    if (i == -1) {
        i = D_01B0B9E0;
    }
    return &D_01B0B9F0[i];
}
