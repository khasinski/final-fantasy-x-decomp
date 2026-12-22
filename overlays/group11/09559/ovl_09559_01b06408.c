/* Overlay 09559: rank 560 control transform setter (0x01B06408..0x01B06478). */
#include "scene_camera.h"
#include "vu0.h"

SceneCamera *func_01B02810(int);
void pppGetRotMatrixY(void *, int);
void sceVu0InversMatrix(void *, void *);

void scene_camera_set_yaw_pos(u_long128 *a0, int a1) {
    SceneCamera *c = func_01B02810(0);
    c->useMatrix = 1;
    pppGetRotMatrixY(c->transform, -a1 - 0x4000);
    MMI_COPY_VEC_A3(&c->transform[3], a0);
    sceVu0InversMatrix(c->transpose, c->transform);
}
