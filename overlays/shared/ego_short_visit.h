#ifndef FFX_P6_SHORT_VISIT_H
#define FFX_P6_SHORT_VISIT_H

#include "ego_node.h"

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
static inline void EgoVisitShortChildren(EgoShortVisit *m)
{
    EgoNode *root = m->cur;

    if (root->mark == m->mark) {
        m->done = 0;
    } else {
        EgoNode *cur = root->last;
        while (cur != root) {
            m->cur = cur;
            cur = cur->prev;
            EgoVisitShortNode(m->cur, m);
        }
        m->cur = root;
        root->mark = m->mark;
        m->done = 1;
    }
}

#endif
