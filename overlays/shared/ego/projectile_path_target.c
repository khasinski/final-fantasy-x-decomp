#include "shared/battle/effect_resource_nodes.h"
#include "shared/ego/node/attach.h"

/* Arguments of EgoThTgt_init, see ego_th_tgt_init. */
typedef struct {
    LinkedEffectNode *target;
    EgoNode *parent;
    EgoVec *position;
    LinkedEffectNode *link;
} ThTgtInit;

extern EgoClass g_ego_th_tgt_class; /* EgoThTgt */

void EgoThTgt_init(ThTgtInit *arg)
{
    LinkedEffectNode *target = arg->target;

    EgoAttachNode(&target->node.node, arg->parent, &g_ego_th_tgt_class);
    target->source = arg->position;
    target->link = arg->link;
}
