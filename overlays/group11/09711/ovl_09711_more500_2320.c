#include "scene_camera.h"

extern SceneCamera D_01B0B430[];

void func_01B02368(SceneCamera *);

void scene_camera_update_all(void)
{
    int i;
    SceneCamera *p = D_01B0B430;
    for (i = 2; i >= 0; i--, p++) {
        func_01B02368(p);
    }
}
