#include "character_overlay.h"

typedef struct {
    CharacterDraw *draw;
    int mode;
    u32 *tex0;
} ModeMessage;

void EgoChrOvr_set_mode(ModeMessage *args)
{
    CharacterDraw *draw = args->draw;
    int mode = args->mode;

    draw->flags &= ~2;
    switch (mode) {
    case 0:
        draw->flags |= 2;
        break;
    case 2:
        draw->flags |= 2;
    case 1:
        draw->tex0[0] = args->tex0[0];
        draw->tex0[1] = args->tex0[1];
        break;
    }
    draw->mode = args->mode;
}
