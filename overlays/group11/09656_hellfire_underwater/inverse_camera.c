#include "shared/particle/model_particle_scene.h"

void effect_copy_screen_camera_mtx(void *screen, void *camera);
void sceVu0InversMatrix(void *dst, void *src);

void particle_model_inv_cam_mtx(ParticleModel *model)
{
    float screen[4][4];
    float camera[4][4];

    effect_copy_screen_camera_mtx(screen, camera);
    sceVu0InversMatrix(model->matrix, camera);
}
