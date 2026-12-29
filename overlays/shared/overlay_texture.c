#include "shared/ego/character/power_character_overlay.h"

typedef struct {
    EgoChrOvr *overlay;
    int mode;
    int *values;                /* two, not used in mode 0 */
} ChrOvrTexMode;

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
