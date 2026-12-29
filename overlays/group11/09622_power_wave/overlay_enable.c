#include "shared/ego/character/power_character_overlay.h"

void EgoChrOvr_enable(EgoChrOvr **arg)
{
    EgoChrOvr *overlay = *arg;

    overlay->flags |= 1;
}
