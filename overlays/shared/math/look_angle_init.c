#include "shared/ego/math/look_ang.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_look_ang_class; /* EgoLookAng */

void EgoLookAng_init(EgoLookAngInit *a)
{
    EgoLookAng *o = a->obj;

    EgoLinkChild(&o->base.node, a->parent);
    o->targetPos = a->target;
    o->angleOffset[1] = 0;
    o->angleOffset[2] = 0;
    o->originPos = a->origin;
    o->flag52 = 0;
    o->flag50 = 0;
    o->flag51 = 0;
    o->angleOffset[0] = 0;
    a->obj->base.node.klass = &g_ego_look_ang_class;
}
