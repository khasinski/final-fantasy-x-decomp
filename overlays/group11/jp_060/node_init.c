/* Three classes in the earlier scene have their own copy of this constructor. */
#include "shared/ego/effect_scheduler.h"

extern EgoClass g_ego_node_class;

void EgoNode_init(EgoAttachArg *arg)
{
    EgoNode *node;
    EgoNode *parent;

#ifndef FFX_EGO_SET_CLASS_LAST
    arg->node->klass = &g_ego_node_class;
#endif
    node = arg->node;
    parent = arg->parent;
    node->mark = 255;
    node->first = node->last = node;
    node->parent = parent;
    if (parent != 0) {
        node->next = parent;
        node->prev = parent->last;
        parent->last->next = node;
        parent->last = node;
        parent->count++;
    }
#ifdef FFX_EGO_SET_CLASS_LAST
    arg->node->klass = &g_ego_node_class;
#endif
}
