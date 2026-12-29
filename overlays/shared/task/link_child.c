/* Shared P6 -O2 helper: EgoNode append child (hash 2c52c1, 52B). */
#include "shared/ego/node/children.h"

void EgoNode_append_child(EgoAppendChildArg *arg)
{
    EgoNode *p = arg->parent;
    EgoNode *n = arg->child;

    n->next = p;
    p->count++;
    n->prev = p->last;
    p->last->next = n;
    p->last = n;
    n->parent = p;
}
