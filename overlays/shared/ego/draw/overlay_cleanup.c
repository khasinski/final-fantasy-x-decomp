#include "smoke_character_overlay.h"
#include "shared/battle/resident_api.h"


int EgoChrOvr_cleanup(EgoChrOvr **a)
{
    void *s0 = (void *)(*a)->chr->chr;

    Ch_TextureSetImageBase(s0, -1, -1);
    return Ch_TextureSetClutBase(s0, -1, -1);
}
