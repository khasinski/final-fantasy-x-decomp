#include "common.h"

extern u8 *D_01B0A480;

void Sg_SetFocus(int a0, int a1);
void effect_screen_fade_gray_start(void *a0, int a1, int a2, float f0, float f1);

void yojimbo_summon_fade_in(void)
{
    u8 *s0 = D_01B0A480;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(s0 + 0xE40, 0x1E, 0, 1.0f, 0.5f);
}
