#include "p6_overlay.h"

/* F2 TU rank 104: append a child to a EgoNode. Compiled with -O0. */

typedef struct EgoAddArg {
    EgoNode *parent;
    EgoNode *node;
} EgoAddArg;

void EgoNode_append_child(register EgoAddArg *a)
{
    EgoNode *parent = a->parent;
    EgoNode *node = a->node;

    node->next = parent;
    node->prev = parent->last;
    parent->last->next = node;
    parent->last = node;
    node->parent = parent;
    parent->count++;
}
