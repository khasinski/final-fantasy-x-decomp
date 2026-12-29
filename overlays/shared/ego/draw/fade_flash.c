#include "shared/color/color_transition.h"

extern void EgoFlash_start_fade(ColorTransitionMessage *);

void EgoFlash_start_fade_and_detach(ColorTransitionMessage *message)
{
    EgoFlash_start_fade(message);
    message->transition->flags |= 1;
}
