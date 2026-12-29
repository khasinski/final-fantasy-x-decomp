#ifndef FFX_EGO_CHILDREN_H
#define FFX_EGO_CHILDREN_H

#include "ego_node.h"

/* These messages name the parent first, unlike EgoAttachArg. The child
 * is already initialized, so its mark and its own children are preserved. */
typedef struct {
    EgoNode *parent;
    EgoNode *child;
} EgoAppendChildArg;

static inline void EgoAppendChild(EgoAppendChildArg *arg)
{
    EgoNode *parent = arg->parent;
    EgoNode *child = arg->child;

    child->next = parent;
    parent->count++;
    child->prev = parent->last;
    parent->last->next = child;
    parent->last = child;
    child->parent = parent;
}

static inline void EgoDetachChild(EgoNode *node)
{
    EgoNode *parent = node->parent;

    if (parent != 0) {
        parent->count--;
        if (node->next == parent) {
            parent->last = node->prev;
        } else {
            node->next->prev = node->prev;
        }
        if (node->prev == parent) {
            parent->first = node->next;
        } else {
            node->prev->next = node->next;
        }
        node->prev = node;
        node->next = node;
        node->parent = 0;
    }
}

#endif
