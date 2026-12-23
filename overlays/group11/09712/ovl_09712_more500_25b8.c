#include "scene_camera.h"

extern int D_01B0B2F0;
extern SceneCamera D_01B0B300[];

SceneCamera *scene_camera_get_slot(int i)
{
    if (i == -1) {
        i = D_01B0B2F0;
    }
    return &D_01B0B300[i];
}
