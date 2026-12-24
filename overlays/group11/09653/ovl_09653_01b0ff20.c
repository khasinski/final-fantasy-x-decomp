#include "p6_overlay.h"
#include "ego_children.h"

void EgoNode_append_child(EgoAppendChildArg *args)
{
    EgoNode *p = args->parent;
    EgoNode *c = args->child;

    c->next = p;
    c->prev = p->last;
    p->last->next = c;
    p->last = c;
    c->parent = p;
    p->count++;
}
