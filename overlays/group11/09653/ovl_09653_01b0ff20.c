#include "p6_overlay.h"

typedef struct {
    EgoNode *parent;
    EgoNode *child;
} ArgFF20;

void EgoNode_append_child(ArgFF20 *arg)
{
    EgoNode *p = arg->parent;
    EgoNode *c = arg->child;

    c->next = p;
    c->prev = p->last;
    p->last->next = c;
    p->last = c;
    c->parent = p;
    p->count++;
}
