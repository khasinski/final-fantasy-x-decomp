#include "scene_camera.h"

extern int D_01B07018;
extern SceneCamera D_01B07020[];

int func_01B01D90(void)
{
    return D_01B07018;
}

SceneCamera *scene_camera_get_slot(int i)
{
    if (i == -1) {
        i = D_01B07018;
    }
    return &D_01B07020[i];
}
