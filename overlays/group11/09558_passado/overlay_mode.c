#include "character_overlay.h"

typedef struct {
    CharacterDraw *obj;
    int mode;
    int *pair;
} ModeMessage;

void EgoChrOvr_set_mode(ModeMessage *a0)
{
    CharacterDraw *o = a0->obj;
    int mode = a0->mode;

    o->flags &= ~2;
    switch (mode) {
    case 0:
        o->flags |= 2;
        break;
    case 2:
        o->flags |= 2;
    case 1:
        o->pair[0] = a0->pair[0];
        o->pair[1] = a0->pair[1];
        break;
    }
    o->mode = a0->mode;
}
