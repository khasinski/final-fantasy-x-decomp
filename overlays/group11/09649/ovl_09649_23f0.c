#include "model_particle_scene.h"
#include "vu0.h"

extern u8 g_particle_mgr[];
extern ParticleScene9649 *g_scene_work;
extern ParticleModel *particle_mgr_start(void *, ParticleModel *, int, int, int, ParticleModelUpdate, float);

void hellfire_short_origin_flame_start(void)
{
    ParticleScene9649 *scene = g_scene_work;
    ParticleModel *model = &scene->originModel;

    particle_mgr_start(g_particle_mgr, model, 6, 0, 0, 0, 0.180000007f);
    MMI_COPY_VEC_A3(model->position, scene->origin);
    model->heading = scene->heading;
}
