#include "common.h"

extern void effect_chr_load_start(int);
extern int effect_chr_load_poll(int);

void func_01B00F00(void)
{
    effect_chr_load_start(0x3013);
}

int func_01B00F08(void)
{
    return effect_chr_load_poll(0x3013) == 1;
}
