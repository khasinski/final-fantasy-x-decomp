/* Overlay 09559: control, actor and pool helpers. */
#include "scene_camera.h"

extern SceneCamera g_scene_cameras[];

void scene_camera_update_slot(SceneCamera *);

void scene_camera_update_all(void)
{
    int i;
    SceneCamera *p = g_scene_cameras;
    for (i = 2; i >= 0; i--, p++) {
        scene_camera_update_slot(p);
    }
}
