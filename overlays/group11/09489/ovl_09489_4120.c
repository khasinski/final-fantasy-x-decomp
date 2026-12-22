#define CLEAR_COLOR EgoNode_detach
#include "color_transition_update.h"

void func_01B04120(EgoIter *it)
{
    UpdateColorTransition(it);
}

void func_01B042A8(ColorTransitionMessage *a)
{
    ColorTransition *o = a->transition;
    sceVu0SubVector(&o->delta, &o->target, &o->current);
    o->step = a->step;
    o->remaining = a->repetitions;
    o->phase = 0.0f;
}
