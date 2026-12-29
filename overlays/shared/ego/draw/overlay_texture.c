#include "shared/ego/character/power_character_overlay.h"

typedef struct {
    EgoChrOvr *overlay;
    int mode;
    u32 *tex0;                  /* not used in mode 0 */
} ChrOvrTexMode;

void EgoChrOvr_set_tex_mode(ChrOvrTexMode *msg)
{
    EgoChrOvr *overlay = msg->overlay;
    int mode = msg->mode;

    overlay->flags &= ~2;
    switch (mode) {
    case 0:
        overlay->flags |= 2;
        break;
    case 2:
        overlay->flags |= 2;
        /* fallthrough */
    case 1:
        overlay->tex0[0] = msg->tex0[0];
        overlay->tex0[1] = msg->tex0[1];
        break;
    }
    overlay->texMode = msg->mode;
}
