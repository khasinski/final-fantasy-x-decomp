#include "model_particle_scene.h"

extern ParticleScene9351 *D_01B0E828;
extern u8 D_01B0D6B8[];
extern ParticleModel D_01B0D700;

extern void effect_task_free(P8Task *);
extern void func_01B08F88(void *, void *);

void func_01B05608(void)
{
    ParticleScene9351 *s0 = D_01B0E828;
    P8Task *p = s0->updateTask;

    if (p != 0) {
        effect_task_free(p);
        s0->updateTask = 0;
    }
    func_01B08F88(D_01B0D6B8, &D_01B0D700);
}
