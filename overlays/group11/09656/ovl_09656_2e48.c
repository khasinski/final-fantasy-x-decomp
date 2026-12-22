#include "model_particle_scene.h"
#include "vu0.h"

extern u8 D_01B0A860[];
extern ParticleScene9607 *D_01B0A988;

void effect_task_free(P8Task *a0);
void func_01B06558(void *a0, void *a1);
extern s32 func_01B060E8(void *, ParticleModel *, int, int, int, ParticleModelUpdate, float);

void func_01B02E48(void)
{
    ParticleScene9607 *s1 = D_01B0A988;

    if (s1->updateTask != 0) {
        effect_task_free(s1->updateTask);
        s1->updateTask = 0;
    }
    func_01B06558(D_01B0A860, &s1->sourceModel);
    func_01B06558(D_01B0A860, &s1->model);
}

void func_01B02EA8(void)
{
    ParticleScene9607 *s0 = D_01B0A988;
    ParticleModel *model = &s0->sourceModel;

    func_01B060E8(D_01B0A860, model, 5, 0, 0, 0, 0.15f);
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
