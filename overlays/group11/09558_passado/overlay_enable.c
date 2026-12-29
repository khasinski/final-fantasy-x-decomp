#include "character_overlay.h"

void EgoChrOvr_enable(CharacterDraw **arg)
{
    CharacterDraw *n = *arg;
    n->flags |= 1;
}
