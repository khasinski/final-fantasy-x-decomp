#include "ovl_09468_node.h"
#include "ovl_resident.h"


void EgoWotPart_start_scale_lerp(Msg2A18 *m) {
    Ovl9468Node *o = m->obj;
    u16 h;
    o->col30[0] = (float)o->particle.scale[0] * (1.0f / 4096.0f);
    o->col30[1] = (float)o->particle.scale[1] * (1.0f / 4096.0f);
    o->col30[2] = (float)o->particle.scale[2] * (1.0f / 4096.0f);
    o->col30[3] = (float)o->particle.scale[3] * (1.0f / 4096.0f);
    sceVu0CopyVector(o->dst40, m->vec);
    h = m->h08;
    o->duration = h;
    o->framesLeft = h;
    o->flags |= 1U;
}
