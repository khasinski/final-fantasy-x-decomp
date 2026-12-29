#include "character_overlay.h"

typedef struct {
    CharacterDraw *draw;
    int frames;
    int mode;
} RampMessage;

void EgoChrOvr_start_ramp(RampMessage *a0)
{
    CharacterDraw *draw = a0->draw;
    float step = 1.0f;

    draw->progress = step;
    step /= a0->frames;
    draw->hA8 = a0->mode;
    draw->flags |= 8;
    draw->step = step;
}
