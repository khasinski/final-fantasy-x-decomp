#include "common.h"

extern void effect_chr_load_start(int);
extern int effect_chr_load_poll(int);

void kozuka_load_props(void)
{
    effect_chr_load_start(0x3019);
    effect_chr_load_start(0x301F);
}

int kozuka_poll_props(void)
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
