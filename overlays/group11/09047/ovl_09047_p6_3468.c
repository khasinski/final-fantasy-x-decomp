/* Shared P6 -O2 helper: EgoNode append child (hash 2c52c1, 52B). */
#include "p6_overlay.h"

typedef struct {
    EgoNode *parent;
    EgoNode *node;
} EgoAppendArg;

void EgoNode_append_child(EgoAppendArg *arg)
{
    EgoNode *p = arg->parent;
    EgoNode *n = arg->node;

    n->next = p;
    p->count++;
    n->prev = p->last;
    p->last->next = n;
    p->last = n;
    n->parent = p;
}
