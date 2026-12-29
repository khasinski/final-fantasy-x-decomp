#include "shared/ego/character/power_character_overlay.h"

typedef struct {
    u16 unk00, unk02;
    int unk04;
    u8 unk08;
} ChrOvrBlend;

typedef struct {
    EgoChrOvr *overlay;
    ChrOvrBlend *blend;
} ChrOvrBlendParams;

void EgoChrOvr_set_blend_params(ChrOvrBlendParams *arg)
{
    ChrOvrBlend *blend = arg->blend;
    EgoChrOvr *overlay = arg->overlay;

    overlay->unkA0 = blend->unk00;
    overlay->unk94 = blend->unk04;
    overlay->unkA2 = blend->unk02;
    overlay->unkAC = blend->unk08;
}
