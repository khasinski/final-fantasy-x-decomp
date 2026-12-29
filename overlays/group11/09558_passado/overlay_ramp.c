#include "character_overlay.h"

typedef struct {
    CharacterDraw *draw;
    int frames;
    int rampWidth;
} RampMessage;

void EgoChrOvr_start_ramp(RampMessage *args)
{
    CharacterDraw *draw = args->draw;
    float step = 1.0f;

    draw->progress = step;
    step /= args->frames;
    draw->rampWidth = args->rampWidth;
    draw->flags |= 8;
    draw->step = step;
}
