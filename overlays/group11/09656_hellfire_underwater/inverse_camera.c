#include "shared/particle/model_particle_scene.h"

void effect_copy_screen_camera_mtx(void *a0, void *a1);
void sceVu0InversMatrix(void *a0, void *a1);

void particle_model_inv_cam_mtx(ParticleModel *model)
{
    float screen[4][4];
    float camera[4][4];

    effect_copy_screen_camera_mtx(screen, camera);
    sceVu0InversMatrix(model->matrix, camera);
}
