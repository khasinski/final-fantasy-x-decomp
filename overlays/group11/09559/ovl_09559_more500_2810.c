#include "scene_camera.h"

extern int D_01B0BB00;
extern SceneCamera D_01B0BB10[];

SceneCamera *scene_camera_get_slot(int i)
{
    if (i == -1) {
        i = D_01B0BB00;
    }
    return &D_01B0BB10[i];
}
