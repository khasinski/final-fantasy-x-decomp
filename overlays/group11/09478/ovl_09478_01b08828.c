#include "paired_scene.h"

extern Scene9478 *D_01B102F0;

int zanmato_is_unslicable_mode(void)
{
    return D_01B102F0->mode == 0;
}
