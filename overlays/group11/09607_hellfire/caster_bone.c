#include "shared/particle/model_particle_scene.h"

extern void effect_target_get_bone_pos(int, int, void *, void *);

void particle_model_track_caster_bone(ParticleModel *model)
{
    effect_target_get_bone_pos(-1, model->arg.value, 0, model->position);
}
