/* Overlay 09559: control, actor and pool helpers. */
#include "scene_camera.h"

extern SceneCamera D_01B0BB10[];

void scene_camera_update_slot(SceneCamera *);

void scene_camera_update_all(void)
{
    int i;
    SceneCamera *p = D_01B0BB10;
    for (i = 2; i >= 0; i--, p++) {
        scene_camera_update_slot(p);
    }
}
