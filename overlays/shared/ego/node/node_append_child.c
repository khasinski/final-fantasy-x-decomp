#include "children.h"

/* F2 TU rank 104: append a child to a EgoNode. Compiled with -O0. */

void EgoNode_append_child(register EgoAppendChildArg *msg)
{
    EgoNode *parent = msg->parent;
    EgoNode *node = msg->child;

    node->next = parent;
    node->prev = parent->last;
    parent->last->next = node;
    parent->last = node;
    node->parent = parent;
    parent->count++;
}
