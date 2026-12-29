#include "particle_node.h"
#include "shared/battle/resident_api.h"


void EgoWotPart_start_scale_lerp(EgoWotPartFade *m) {
    EgoWotPart *o = m->part;
    u16 duration;
    o->startColor.x = (float)o->particle.scale[0] * (1.0f / 4096.0f);
    o->startColor.y = (float)o->particle.scale[1] * (1.0f / 4096.0f);
    o->startColor.z = (float)o->particle.scale[2] * (1.0f / 4096.0f);
    o->startColor.w = (float)o->particle.scale[3] * (1.0f / 4096.0f);
    sceVu0CopyVector(&o->targetColor, m->target);
    duration = m->frames;
    o->duration = duration;
    o->remaining = duration;
    o->flags |= 1U;
}
