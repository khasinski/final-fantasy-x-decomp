#include "shared/battle/attack/paired_scene.h"

extern Scene9478 *g_scene;
extern int effect_chr_load_poll(int);

int zanmato_poll_prop(void)
{
    return effect_chr_load_poll(g_scene->resourceId) == 1;
}
