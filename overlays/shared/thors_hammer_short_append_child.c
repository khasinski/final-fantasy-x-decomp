#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/children.h"

void EgoNode_append_child(EgoAppendChildArg *args)
{
    EgoNode *parent = args->parent;
    EgoNode *child = args->child;

    child->next = parent;
    child->prev = parent->last;
    parent->last->next = child;
    parent->last = child;
    child->parent = parent;
    parent->count++;
}
