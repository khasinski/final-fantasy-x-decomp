#include "ovl_09468_node.h"

void EgoWotPart_cleanup(EgoWotPartRef *m) {
    EgoNode *node;
    EgoNode *parent;

    op_func_before_wot_free((u32)m->part->callbackId);
    node = &m->part->node;
    parent = node->parent;
    if (parent != 0) {
        parent->count--;
        if (node->next == parent) { parent->last = node->prev; } else { node->next->prev = node->prev; }
        if (node->prev == parent) { parent->first = node->next; } else { node->prev->next = node->next; }
        node->prev = node;
        node->next = node;
        node->parent = 0;
    }
}
