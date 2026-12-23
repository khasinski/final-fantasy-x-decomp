#include "common.h"

extern void effect_chr_load_start(int);

void yojimbo_summon_load_gate(void)
{
    effect_chr_load_start(0x3016);
}
