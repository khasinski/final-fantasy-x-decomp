#include "p6_overlay.h"
#include "ego_children.h"

void EgoNode_append_child(EgoAppendChildArg *arg)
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
