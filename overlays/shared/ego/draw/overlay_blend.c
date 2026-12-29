#include "shared/ego/character/power_character_overlay.h"

typedef struct {
    EgoChrOvr *overlay;
    Oef2Clut *clut;
} ChrOvrClut;

void EgoChrOvr_set_blend_params(ChrOvrClut *msg)
{
    Oef2Clut *clut = msg->clut;
    EgoChrOvr *overlay = msg->overlay;

    overlay->clutAddress = clut->address;
    overlay->clutData = clut->data;
    overlay->clutSize16 = clut->size16;
    overlay->clutFormat = clut->format;
}
