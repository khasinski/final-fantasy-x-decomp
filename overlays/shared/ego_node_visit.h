#ifndef FFX_P6_VISIT_H
#define FFX_P6_VISIT_H

#include "ego_node.h"

typedef void (*EgoVisitCallback)(EgoIter *);

static inline void EgoVisitNode(EgoIter *visit)
{
    EgoVisitCallback update = visit->cur->klass->methods[EGO_NODE_VISIT].visit;
    update(visit);
}

static inline void EgoVisitChildren(EgoIter *visit)
{
    EgoNode *node = visit->cur;

    if (node->mark == visit->mark) {
        visit->done = 0;
    } else {
        EgoNode *child = node->last;
        while (child != node) {
            /* Save the link before the callback can detach this child. */
            visit->cur = child;
            child = child->prev;
            EgoVisitNode(visit);
        }
        visit->cur = node;
        node->mark = visit->mark;
        visit->done = 1;
    }
}

#endif
