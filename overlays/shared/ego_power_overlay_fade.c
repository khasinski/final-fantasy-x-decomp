#include "ego_power_character_overlay.h"

typedef struct {
    EgoChrOvr *overlay;
    int frames;
    u16 unk08;
} ChrOvrAlphaFade;

void EgoChrOvr_start_alpha_fade(ChrOvrAlphaFade *arg)
{
    EgoChrOvr *overlay = arg->overlay;
    float frames = arg->frames;
    float rate = 1.0f;
    s16 value;
    u16 unkA8;

    overlay->alphaFade = rate;
    value = arg->unk08;
    unkA8 = value;
    rate /= frames;
    overlay->flags |= 8;
    overlay->unkA8 = unkA8;
    overlay->alphaRate = rate;
}
