#include "model_particle_scene.h"

void effect_copy_screen_camera_mtx(void *a0, void *a1);
void sceVu0InversMatrix(void *a0, void *a1);

void func_01B04ED8(ParticleModel *model)
{
    float m0[4][4];
    float m1[4][4];

    effect_copy_screen_camera_mtx(m0, m1);
    sceVu0InversMatrix(model->matrix, m1);
}
