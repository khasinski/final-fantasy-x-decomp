#include "character_overlay.h"

void EgoChrOvr_set_color_cfg(void *arg)
{
    struct {
        CharacterDraw *draw;
        Oef2Clut *clut;
    } *args = arg;
    CharacterDraw *draw = args->draw;

    draw->clutAddress = args->clut->address;
    draw->clutData = args->clut->data;
    draw->clutSize16 = args->clut->size16;
    draw->clutFormat = args->clut->format;
}
