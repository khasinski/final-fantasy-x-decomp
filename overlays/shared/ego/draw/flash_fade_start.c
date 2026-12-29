/* EE Battle-Effect Overlay: group 0x11, file 09150 (0x01B02D48..0x01B02D98)
 * Shared across open battle-effect containers (80 bytes each)
 */
#include "shared/color/color_transition.h"

void sceVu0SubVector(void *dst, void *a, void *b);

void EgoFlash_start_fade(ColorTransitionMessage *message)
{
    ColorTransition *transition = message->transition;

    sceVu0SubVector(&transition->delta, &transition->target, &transition->current);
    transition->remaining = message->repetitions;
    transition->step = message->step;
    transition->phase = 0.0f;
}
