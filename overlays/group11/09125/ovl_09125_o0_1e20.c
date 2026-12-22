/* Shared P6 -O0 helper: gated dispatch on node b1B flag and global enable. */
#include "p6_overlay.h"

extern int D_01B00040;
extern void EgoNode_visit(EgoIter *it);

void EgoCtrl_visit(EgoIter *it)
{
    if (it->cur->b1B != 0 && D_01B00040 != 0) {
        return;
    } else {
        EgoNode_visit(it);
    }
}
