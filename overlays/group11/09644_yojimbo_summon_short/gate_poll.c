#include "common.h"

extern int effect_chr_load_poll(int);

int yojimbo_summon_poll_gate(void)
{
    return effect_chr_load_poll(0x3016) == 1;
}
