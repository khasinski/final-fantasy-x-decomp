#include "smoke_character_overlay.h"

void EgoChrOvr_set_blend_params(EgoChrOvrClut *msg)
{
    Oef2Clut *clut = msg->clut;
    EgoChrOvr *overlay = msg->overlay;

    overlay->clutAddress = clut->address;
    overlay->clutData = (u8 *)(uptr)clut->data;
    overlay->clutSize16 = clut->size16;
    overlay->clutFormat = clut->format;
}

void EgoChrOvr_start_alpha_fade(EgoChrOvrAlphaFade *msg)
{
    EgoChrOvr *overlay = msg->overlay;
    float frames = (float)msg->frames;
    float value;
    u16 rampWidth;
    u16 flags;
    s16 signedWidth;

    value = 1.0f;
    overlay->progress = value;
    signedWidth = msg->rampWidth;
    flags = overlay->flags | EGO_CHR_OVR_ALPHA_FADE;
    value = value / frames;
    rampWidth = signedWidth;
    overlay->flags = flags;
    overlay->rampWidth = rampWidth;
    overlay->step = value;
}

void EgoChrOvr_enable(EgoChrOvr **msg)
{
    (*msg)->flags |= EGO_CHR_OVR_ENABLED;
}
