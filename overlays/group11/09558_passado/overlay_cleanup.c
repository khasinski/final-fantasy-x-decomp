#include "character_overlay.h"

s32 EgoChrOvr_cleanup_norm(CharacterDraw **arg)
{
    struct Chr *h = ((EgoChr *)(*arg)->source)->chr;

    Ch_TextureSetImageBase(h, -1, -1);
    Ch_TextureSetClutBase(h, -1, -1);
    return Ch_SetCalcNorm(h, 0);
}
