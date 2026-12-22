#include "model_particle_scene.h"

void func_01B04E98(void *a0, void *a1);
void sceVu0InversMatrix(void *a0, void *a1);

void func_01B02710(ParticleModel *model)
{
    float m0[4][4];
    float m1[4][4];

    func_01B04E98(m0, m1);
    sceVu0InversMatrix(model->matrix, m1);
}
