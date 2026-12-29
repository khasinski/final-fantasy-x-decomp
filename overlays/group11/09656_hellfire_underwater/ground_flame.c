#include "shared/particle/model_particle_scene.h"
#include "shared/math/vector_ops.h"

extern u8 g_particle_mgr[];
extern ParticleScene9607 *g_scene_work;

void effect_task_free(P8Task *);
int particle_mgr_free(void *, void *);
extern ParticleModel *particle_mgr_start(void *, ParticleModel *, int, float, int, int, ParticleModelUpdate);

void dark_hellfire_slab_emitter_stop(void)
{
    ParticleScene9607 *scene = g_scene_work;

    if (scene->updateTask != 0) {
        effect_task_free(scene->updateTask);
        scene->updateTask = 0;
    }
    particle_mgr_free(g_particle_mgr, &scene->sourceModel);
    particle_mgr_free(g_particle_mgr, &scene->model);
}

void dark_hellfire_short_ground_flame_start(void)
{
    ParticleScene9607 *scene = g_scene_work;
    ParticleModel *model = &scene->sourceModel;

    particle_mgr_start(g_particle_mgr, model, 5, 0.15f, 0, 0, 0);
    {
        float *position = model->position;
        copy_vec(position, scene->ground);
        model->heading = scene->heading;
        model->position[1] -= 60.0f;
        copy_vec(scene->origin, position);
    }
}
