#include "shared/ego/node/node.h"

void EgoNode_prepend_child(EgoAttachArg *msg) {
    EgoNode *list = msg->node;
    EgoNode *node = msg->parent;
    node->next = list;
    node->prev = list->last;
    list->last->next = node;
    list->last = node;
    node->parent = list;
    list->count++;
}
