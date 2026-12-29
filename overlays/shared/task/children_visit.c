/* Shared P6 -O2 helper: EgoTgts visit (hash 1313a3, 140B). */
#include "shared/ego/effect_scheduler.h"

void EgoNode_visit(EgoIter *it)
{
    EgoNode *root = it->cur;
    EgoNode *n;

    if (root->mark == it->mark) {
        it->done = 0;
        return;
    }
    n = root->last;
    while (n != root) {
        it->cur = n;
        n = n->prev;
        it->cur->klass->methods[EGO_NODE_VISIT].visit(it);
    }
    it->cur = root;
    root->mark = it->mark;
    it->done = 1;
}
