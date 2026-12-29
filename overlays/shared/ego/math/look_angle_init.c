#include "look_ang.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_look_ang_class; /* EgoLookAng */

void EgoLookAng_init(EgoLookAngInit *msg)
{
    EgoLookAng *o = msg->obj;

    EgoLinkChild(&o->base.node, msg->parent);
    o->targetPos = msg->target;
    o->angleOffset[1] = 0;
    o->angleOffset[2] = 0;
    o->originPos = msg->origin;
    o->flag52 = 0;
    o->flag50 = 0;
    o->flag51 = 0;
    o->angleOffset[0] = 0;
    msg->obj->base.node.klass = &g_ego_look_ang_class;
}
