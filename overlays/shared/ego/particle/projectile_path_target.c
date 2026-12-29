#include "shared/battle/effect_resource_nodes.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_th_tgt_class; /* EgoThTgt */

void EgoThTgt_init(EgoThTgtInit *msg)
{
    EgoThTgt *target = msg->target;

    EgoAttachNode(&target->node, msg->parent, &g_ego_th_tgt_class);
    target->position = msg->position;
    target->link = msg->link;
}
