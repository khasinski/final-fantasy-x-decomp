#include "shared/battle/attack/paired_scene.h"

extern Scene9478 *g_scene;

int zanmato_is_unslicable_mode(void)
{
    return g_scene->mode == 0;
}
