#ifndef FFX_P6_SHORT_VISIT_H
#define FFX_P6_SHORT_VISIT_H

#include "node.h"

/* Compact node visit packet. Unlike EgoIter, this occupies only eight bytes on EE. */
typedef struct EgoShortVisit {
    EgoNode *cur;
    u8 done;
    u8 mark;
} EgoShortVisit;

typedef void (*EgoShortCallback)(EgoShortVisit *);

static inline void EgoVisitShortNode(EgoNode *node, EgoShortVisit *visit)
{
    EgoShortCallback callback = node->klass->methods[EGO_NODE_VISIT].visitShort;
    callback(visit);
}

/* The visit method traverses the children from last to first. Save the previous
 * sibling before invoking a callback that may detach the current node. */
static inline void EgoVisitShortChildren(EgoShortVisit *visit)
{
    EgoNode *root = visit->cur;

    if (root->mark == visit->mark) {
        visit->done = 0;
    } else {
        EgoNode *cur = root->last;
        while (cur != root) {
            visit->cur = cur;
            cur = cur->prev;
            EgoVisitShortNode(visit->cur, visit);
        }
        visit->cur = root;
        root->mark = visit->mark;
        visit->done = 1;
    }
}

#endif
