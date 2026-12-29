#include "ego_bg_val_l.h"
#include "shared/draw/vu0_overlay.h"

/* Arguments of EgoBgValL_start_fade, see ego_bg_val_l_start_fade. */
typedef struct {
    EgoBgValL *light;
    int mode;
    float rate;
} BgScaleFade;

/* With `mode` the scales approach their targets by the share `rate` of the rest in every frame. */
void EgoBgValL_start_fade(void *message)
{
    BgScaleFade *arg = message;
    EgoBgValL *light = arg->light;
    int mode = arg->mode;

    light->rate = arg->rate;
    light->progress = 0.0f;
    if (mode) {
        light->flags |= 1;
    } else {
        light->flags &= ~1;
        OVL_SUB_XYZW_2_NR(&light->scaleDelta, &light->targetScale, &light->scale, &light->fogScaleDelta,
                          &light->targetFogScale, &light->fogScale);
    }
}
