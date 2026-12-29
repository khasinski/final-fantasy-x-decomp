#include "effect_particle_api.h"

void particle_obj_init(P8PObj *particle, int delay, int trigger, P8PObjFn on_frame)
{
    particle->delay = delay;
    particle->trigger = trigger;
    particle->on_frame = on_frame;
    particle->flags = 0x8000;
    particle->on_tick = 0;
    particle->slotCallbacks = 0;
    particle->partCallbacks = 0;
    particle->attachment = 0;
    particle->frame = 0;
    particle->param.chr = 0;
    particle->mode = 0;
    particle->rot.v.x = particle->rot.v.y = particle->rot.v.z = particle->rot.v.w = 0.0f;
    particle->trans.v.x = particle->trans.v.y = particle->trans.v.z = 0.0f;
    particle->trans.v.w = 1.0f;
    particle->offset.v.x = particle->offset.v.y = particle->offset.v.z = 0.0f;
    particle->offset.v.w = 1.0f;
    particle->color.v.x = particle->color.v.y = particle->color.v.z = particle->color.v.w = 1.0f;
}
