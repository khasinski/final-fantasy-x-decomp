#define CLEAR_COLOR EgoNode_detach
#include "shared/color/color_transition_update.h"

void EgoFlash_visit(EgoIter *it)
{
    UpdateColorTransition(it);
}
