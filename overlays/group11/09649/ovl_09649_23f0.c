#include "model_particle_scene.h"
#include "vu0.h"

extern u8 D_01B0B130[];
extern ParticleScene9649 *D_01B0B1F8;
extern s32 particle_mgr_start(void *, ParticleModel *, int, int, int, ParticleModelUpdate, float);

void hellfire_short_origin_flame_start(void)
{
    ParticleScene9649 *scene = D_01B0B1F8;
    ParticleModel *model = &scene->originModel;

    particle_mgr_start(D_01B0B130, model, 6, 0, 0, 0, 0.180000007f);
    MMI_COPY_VEC_A3(model->position, scene->origin);
    model->heading = scene->heading;
}
