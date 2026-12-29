#include "shared/ego/character/power_character_overlay.h"

void EgoChrOvr_enable(EgoChrOvr **msg)
{
    EgoChrOvr *overlay = *msg;

    overlay->flags |= 1;
}
