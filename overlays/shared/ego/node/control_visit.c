/* Shared P6 -O0 helper: gated dispatch on node b1B flag and global enable. */
#include "shared/ego/effect_scheduler.h"

extern int g_update_paused;
extern void EgoNode_visit(EgoIter *it);

void EgoCtrl_visit(EgoIter *it)
{
    if (it->cur->b1B != 0 && g_update_paused != 0) {
        return;
    } else {
        EgoNode_visit(it);
    }
}
