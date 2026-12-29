#include "shared/particle/model_particle_scene.h"

void hellfire_blast_wave_grow_update(ParticleModel *model)
{
    float f;

    if (model->frame > 0x50) {
        model->update = 0;
    }
    f = model->modelScale[0] + 0.00067500007f;
    model->modelScale[3] = f;
    model->modelScale[2] = f;
    model->modelScale[1] = f;
    model->modelScale[0] = f;
}
