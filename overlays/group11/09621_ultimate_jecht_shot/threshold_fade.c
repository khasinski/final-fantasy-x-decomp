#include "ego_bg_val_l.h"

/* Arguments of EgoBgValL_start_fade_with_threshold, see ego_bg_val_l_start_fade_with_threshold. */
typedef struct {
    EgoBgValL *light;
    int mode;
    float rate, endThreshold;
} BgScaleFadeEnd;

void EgoBgValL_start_fade_with_threshold(void *message)
{
    BgScaleFadeEnd *arg = message;
    EgoBgValL *light;

    EgoBgValL_start_fade(arg);
    light = arg->light;
    light->endThreshold = arg->endThreshold;
    light->flags |= 4;
}
