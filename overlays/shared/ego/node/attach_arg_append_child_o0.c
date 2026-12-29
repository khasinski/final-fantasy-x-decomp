/* Shared P6 -O0 helper (711 instances): append child node to parent's circular list. */
#include "shared/ego/effect_scheduler.h"

void EgoNode_append_child(EgoAttachArg *msg)
{
    EgoNode *parent = msg->node;
    EgoNode *child = msg->parent;

    child->next = parent;
    child->prev = parent->last;
    parent->last->next = child;
    parent->last = child;
    child->parent = parent;
    parent->count++;
}
