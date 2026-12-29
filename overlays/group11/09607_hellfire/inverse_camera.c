#include "shared/particle/model_particle_scene.h"

void effect_copy_screen_camera_mtx(void *screen, void *camera);
void sceVu0InversMatrix(void *dst, void *src);

void particle_model_inv_cam_mtx(ParticleModel *model)
{
    float m0[4][4];
    float m1[4][4];

    effect_copy_screen_camera_mtx(m0, m1);
    sceVu0InversMatrix(model->matrix, m1);
}
