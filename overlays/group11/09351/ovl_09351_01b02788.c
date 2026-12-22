#include "model_particle_scene.h"

extern void effect_target_get_bone_pos(int, int, int, void *);

void func_01B02788(ParticleModel *model)
{
    effect_target_get_bone_pos(-1, model->arg.value, 0, model->position);
}
