#include "common.h"

extern void effect_chr_load_start(int);
extern int effect_chr_load_poll(int);

void func_01B01428(void)
{
    effect_chr_load_start(0x3019);
    effect_chr_load_start(0x301F);
}

int func_01B01448(void)
{
    int r = effect_chr_load_poll(0x3019);

    if (r != 1) {
        return 0;
    }
    if (effect_chr_load_poll(0x301F) != 1) {
        r = 0;
    }
    return r;
}
