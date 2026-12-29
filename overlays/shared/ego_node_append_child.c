#include "ego_children.h"

/* F2 TU rank 104: append a child to a EgoNode. Compiled with -O0. */

void EgoNode_append_child(register EgoAppendChildArg *a)
{
    EgoNode *parent = a->parent;
    EgoNode *node = a->child;

    node->next = parent;
    node->prev = parent->last;
    parent->last->next = node;
    parent->last = node;
    node->parent = parent;
    parent->count++;
}
