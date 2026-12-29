#include "shared/ego/character/power_character_overlay.h"

typedef struct {
    EgoChrOvr *overlay;
    int mode;
    int *values;                /* two, not used in mode 0 */
} ChrOvrTexMode;

typedef struct {
    u16 unk00, unk02;
    int unk04;
    u8 unk08;
} ChrOvrBlend;

typedef struct {
    EgoChrOvr *overlay;
    ChrOvrBlend *blend;
} ChrOvrBlendParams;

void EgoChrOvr_set_tex_mode(ChrOvrTexMode *arg)
{
    EgoChrOvr *overlay = arg->overlay;
    int mode = arg->mode;

    overlay->flags &= ~2;
    switch (mode) {
    case 0:
        overlay->flags |= 2;
        break;
    case 2:
        overlay->flags |= 2;
        /* fallthrough */
    case 1:
        overlay->unk60 = arg->values[0];
        overlay->unk64 = arg->values[1];
        break;
    }
    overlay->texMode = arg->mode;
}

void EgoChrOvr_set_blend_params(ChrOvrBlendParams *arg)
{
    ChrOvrBlend *blend = arg->blend;
    EgoChrOvr *overlay = arg->overlay;

    overlay->unkA0 = blend->unk00;
    overlay->unk94 = blend->unk04;
    overlay->unkA2 = blend->unk02;
    overlay->unkAC = blend->unk08;
}
