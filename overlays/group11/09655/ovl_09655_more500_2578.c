#include "scene_camera.h"

extern SceneCamera D_01B0B9F0[];

void func_01B025C0(SceneCamera *);

void scene_camera_update_all(void)
{
    int i;
    SceneCamera *p = D_01B0B9F0;
    for (i = 2; i >= 0; i--, p++) {
        func_01B025C0(p);
    }
}
