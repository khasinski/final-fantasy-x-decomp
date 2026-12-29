#include "shared/battle/effect_resource_nodes.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_th_tgt_class; /* EgoThTgt */

void EgoThTgt_init(EgoThTgtInit *arg)
{
    EgoThTgt *target = arg->target;

    EgoAttachNode(&target->node, arg->parent, &g_ego_th_tgt_class);
    {
        EgoVec *position = arg->position;
        EgoThTgt *link = arg->link;
        target->link = link;
        target->position = position;
    }
}
