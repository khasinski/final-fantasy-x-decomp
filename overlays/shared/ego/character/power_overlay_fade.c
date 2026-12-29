#include "power_character_overlay.h"

typedef struct {
    EgoChrOvr *overlay;
    int frames;
    u16 rampWidth;
} ChrOvrAlphaFade;

void EgoChrOvr_start_alpha_fade(ChrOvrAlphaFade *msg)
{
    EgoChrOvr *overlay = msg->overlay;
    float frames = msg->frames;
    float rate = 1.0f;
    s16 value;
    u16 rampWidth;

    overlay->alphaFade = rate;
    value = msg->rampWidth;
    rampWidth = value;
    rate /= frames;
    overlay->flags |= 8;
    overlay->rampWidth = rampWidth;
    overlay->alphaRate = rate;
}
