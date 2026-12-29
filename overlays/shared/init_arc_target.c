#include "effect_resource_nodes.h"
#include "ego_attach.h"

extern EgoClass g_ego_th_tgt_class; /* EgoThTgt */

void EgoThTgt_init(LinkedEffectInit *arg)
{
    LinkedEffectNode *target = arg->node;

    EgoAttachNode(&target->node.node, arg->parent, &g_ego_th_tgt_class);
    {
        EgoVec *source = arg->source;
        LinkedEffectNode *link = arg->link;
        target->link = link;
        target->source = source;
    }
}
