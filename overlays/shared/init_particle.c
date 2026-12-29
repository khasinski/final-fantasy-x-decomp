#include "effect_particle_api.h"

void particle_obj_init(P8PObj *o, int delay, int trigger, P8PObjFn on_frame)
{
    o->delay = delay;
    o->trigger = trigger;
    o->on_frame = on_frame;
    o->flags = 0x8000;
    o->on_tick = 0;
    o->slotCallbacks = 0;
    o->partCallbacks = 0;
    o->attachment = 0;
    o->frame = 0;
    o->param.chr = 0;
    o->mode = 0;
    o->rot.v.x = o->rot.v.y = o->rot.v.z = o->rot.v.w = 0.0f;
    o->trans.v.x = o->trans.v.y = o->trans.v.z = 0.0f;
    o->trans.v.w = 1.0f;
    o->offset.v.x = o->offset.v.y = o->offset.v.z = 0.0f;
    o->offset.v.w = 1.0f;
    o->color.v.x = o->color.v.y = o->color.v.z = o->color.v.w = 1.0f;
}
