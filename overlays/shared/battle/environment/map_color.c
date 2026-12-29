#include "shared/target/effect_targets.h"

/* F3 TU rank 209. */

void effect_set_map_color_mod(int on)
{
    if (on == 1) {
        yiRenderEnable(4);
    } else {
        yiRenderDisable(4);
    }
}
