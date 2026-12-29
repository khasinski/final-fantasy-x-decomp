#include "shared/ego/character/power_character_overlay.h"

typedef struct {
    EgoChrOvr *overlay;
    int mode;
    u32 *tex0;                  /* not used in mode 0 */
} ChrOvrTexMode;

typedef struct {
    EgoChrOvr *overlay;
    Oef2Clut *clut;
} ChrOvrClut;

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
        overlay->tex0[0] = arg->tex0[0];
        overlay->tex0[1] = arg->tex0[1];
        break;
    }
    overlay->texMode = arg->mode;
}

void EgoChrOvr_set_blend_params(ChrOvrClut *arg)
{
    Oef2Clut *clut = arg->clut;
    EgoChrOvr *overlay = arg->overlay;

    overlay->clutAddress = clut->address;
    overlay->clutData = clut->data;
    overlay->clutSize16 = clut->size16;
    overlay->clutFormat = clut->format;
}
