#include "smoke_character_overlay.h"

void EgoChrOvr_set_blend_params(EgoChrOvrClut *a)
{
    Oef2Clut *a1 = a->clut;
    EgoChrOvr *a2 = a->overlay;

    a2->clutAddress = a1->address;
    a2->clutData = (u8 *)(uptr)a1->data;
    a2->clutSize16 = a1->size16;
    a2->clutFormat = a1->format;
}

void EgoChrOvr_start_alpha_fade(EgoChrOvrAlphaFade *a)
{
    EgoChrOvr *v1 = a->overlay;
    float d = (float)a->frames;
    float f0;
    u16 h08;
    u16 v0;
    s16 h08_s;

    f0 = 1.0f;
    v1->progress = f0;
    h08_s = a->rampWidth;
    v0 = v1->flags | EGO_CHR_OVR_ALPHA_FADE;
    f0 = f0 / d;
    h08 = h08_s;
    v1->flags = v0;
    v1->rampWidth = h08;
    v1->step = f0;
}

void EgoChrOvr_enable(EgoChrOvr **a)
{
    (*a)->flags |= EGO_CHR_OVR_ENABLED;
}
