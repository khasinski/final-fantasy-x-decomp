#include "model_particle_scene.h"

extern u8 D_01B0BB70[];
extern ParticleScene9607 *D_01B0BC98;

void effect_task_free(P8Task *a0);
void func_01B07760(void *a0, void *a1);

void func_01B04078(void)
{
    ParticleScene9607 *s1 = D_01B0BC98;

    if (s1->updateTask != 0) {
        effect_task_free(s1->updateTask);
        s1->updateTask = 0;
    }
    func_01B07760(D_01B0BB70, &s1->sourceModel);
    func_01B07760(D_01B0BB70, &s1->model);
}
