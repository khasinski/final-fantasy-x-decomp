#include "common.h"

extern void effect_chr_load_start(int);
extern int effect_chr_load_poll(int);

void shiva_summon_short_load_cloak(void)
{
    effect_chr_load_start(0x3013);
}

int shiva_summon_short_poll_cloak(void)
{
    return effect_chr_load_poll(0x3013) == 1;
}
