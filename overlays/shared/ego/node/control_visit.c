/* Shared P6 -O0 helper: visits a node unless it is pausable and the game is paused. */
#include "shared/ego/effect_scheduler.h"

extern int g_update_paused;
extern void EgoNode_visit(EgoIter *it);

void EgoCtrl_visit(EgoIter *it)
{
    if (it->cur->pausable != 0 && g_update_paused != 0) {
        return;
    } else {
        EgoNode_visit(it);
    }
}
