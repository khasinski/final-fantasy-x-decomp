#include "common.h"

extern int effect_chr_load_poll(int);

int ovl_09644_0fd8(void)
{
    return effect_chr_load_poll(0x3016) == 1;
}
