#include "common.h"

extern s32 effect_chr_load_poll(s32);

s32 zanmato_short_poll_prop(void)
{
    return effect_chr_load_poll(0x3018) == 1;
}
