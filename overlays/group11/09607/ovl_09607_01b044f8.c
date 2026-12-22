#include "model_particle_scene.h"

#include "ovl_resident.h"
extern ParticleScene9607 *D_01B0BC98;

void *func_01B09058(int a0);

void func_01B044F8(float *out)
{
    float m[4][4];
    ParticleScene9607 *scene = D_01B0BC98;

    sceVu0InversMatrix(m, func_01B09058(0));
    sceVu0ApplyMatrix(out, m, scene->ground);
}
