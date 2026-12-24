#include "ego_th.h"

extern EgoClass g_ego_th_tgt_class; /* EgoThTgt */

void EgoThTgt_init_with_aux(EgoThTgtInit *args)
{
    EgoThTgt *node = args->target;
    EgoNode *parent = args->parent;

    node->node.klass = &g_ego_th_tgt_class;
    node->node.mark = 0xFF;
    node->node.last = &node->node;
    node->node.first = &node->node;
    node->node.parent = parent;
    node->node.b1B = 0;

    if (parent != 0) {
        node->node.next = parent;
        node->node.prev = parent->last;
        if (parent->last == parent) {
            parent->first = &node->node;
        } else {
            parent->last->next = &node->node;
        }
        parent->last = &node->node;
        parent->count++;
    }

    {
        EgoVec *position = args->position;
        EgoThTgt *link = args->link;
        node->link = link;
        node->position = position;
        if (link != 0) {
            void *nextPath = &link->pos;
            node->nextPath = nextPath;
            return;
        }
        node->nextPath = 0;
    }
}
