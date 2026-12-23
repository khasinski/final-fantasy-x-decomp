#include "model_node.h"

s32 EgoChrOvr_cleanup_norm(CharacterDraw **arg)
{
    struct Chr *h = (*arg)->source->character;

    Ch_TextureSetImageBase(h, -1, -1);
    Ch_TextureSetClutBase(h, -1, -1);
    return Ch_SetCalcNorm(h, 0);
}
