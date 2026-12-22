#include "common.h"

extern s32 effect_chr_load_poll(s32);

s32 ovl_09654_01b03df8(void)
{
    return effect_chr_load_poll(0x3018) == 1;
}
