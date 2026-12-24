#include "model_particle_scene.h"
#include "vu0.h"

extern u8 g_particle_mgr[];
extern ParticleScene9607 *g_scene_work;

void effect_task_free(P8Task *a0);
void particle_mgr_free(void *a0, void *a1);
extern s32 particle_mgr_start(void *, ParticleModel *, int, int, int, ParticleModelUpdate, float);

void dark_hellfire_slab_emitter_stop(void)
{
    ParticleScene9607 *s1 = g_scene_work;

    if (s1->updateTask != 0) {
        effect_task_free(s1->updateTask);
        s1->updateTask = 0;
    }
    particle_mgr_free(g_particle_mgr, &s1->sourceModel);
    particle_mgr_free(g_particle_mgr, &s1->model);
}

void dark_hellfire_short_ground_flame_start(void)
{
    ParticleScene9607 *s0 = g_scene_work;
    ParticleModel *model = &s0->sourceModel;

    particle_mgr_start(g_particle_mgr, model, 5, 0, 0, 0, 0.15f);
    {
        float *dst = model->position;
        float *src = s0->ground;
        MMI_COPY_VEC_A3(dst, src);
        model->heading = s0->heading;
        model->position[1] -= 60.0f;
        {
            float *dst2 = s0->origin;
            MMI_COPY_VEC_A3(dst2, dst);
        }
    }
}
