#include "effect_resource_nodes.h"
#include "p6_attach.h"

/* Arguments of EgoThTgt_init, see ego_th_tgt_init. */
typedef struct {
    LinkedEffectNode *target;
    EgoNode *parent;
    EgoVec *position;
    LinkedEffectNode *link;
} ThTgtInit;

extern EgoClass g_vtable_d3f8; /* EgoThTgt */

void EgoThTgt_init(ThTgtInit *arg)
{
    LinkedEffectNode *target = arg->target;

    EgoAttachNode(&target->node.node, arg->parent, &g_vtable_d3f8);
    target->source = arg->position;
    target->link = arg->link;
}
