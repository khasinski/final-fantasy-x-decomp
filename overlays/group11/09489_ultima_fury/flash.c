#define CLEAR_COLOR EgoNode_detach
#include "shared/color/color_transition_update.h"

void EgoFlash_visit(EgoIter *it)
{
    UpdateColorTransition(it);
}

void EgoFlash_start_fade(ColorTransitionMessage *a)
{
    ColorTransition *o = a->transition;
    sceVu0SubVector(&o->delta, &o->target, &o->current);
    o->step = a->step;
    o->remaining = a->repetitions;
    o->phase = 0.0f;
}
