#include "paired_scene.h"

extern Scene9478 *D_01B102F0;
extern int effect_chr_load_poll(int);

int func_01B05B10(void)
{
    return effect_chr_load_poll(D_01B102F0->resourceId) == 1;
}
