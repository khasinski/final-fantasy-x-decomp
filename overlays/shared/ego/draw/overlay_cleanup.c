#include "smoke_character_overlay.h"
#include "shared/battle/resident_api.h"


int EgoChrOvr_cleanup(EgoChrOvr **msg)
{
    void *chr = (void *)(*msg)->chr->chr;

    Ch_TextureSetImageBase(chr, -1, -1);
    return Ch_TextureSetClutBase(chr, -1, -1);
}
