#include "power_character_overlay.h"

typedef struct {
    EgoChrOvr *overlay;
    int frames;
    u16 rampWidth;
} ChrOvrAlphaFade;

void EgoChrOvr_start_alpha_fade(ChrOvrAlphaFade *arg)
{
    EgoChrOvr *overlay = arg->overlay;
    float frames = arg->frames;
    float rate = 1.0f;
    s16 value;
    u16 rampWidth;

    overlay->alphaFade = rate;
    value = arg->rampWidth;
    rampWidth = value;
    rate /= frames;
    overlay->flags |= 8;
    overlay->rampWidth = rampWidth;
    overlay->alphaRate = rate;
}
