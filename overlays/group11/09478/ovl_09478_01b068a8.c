#include "common.h"
#include "ovl_resident.h"

extern u8 *D_01B102F0;

extern void effect_screen_fade_gray_start(void *, int, int, float, float);

void zanmato_fade_in(void)
{
    u8 *s0 = D_01B102F0;

    Sg_SetFocus(0, 0x8000);
    Sg_SetFocus(1, 0x10000);
    effect_screen_fade_gray_start(s0 + 0x17B0, 0x1E, 0, 1.0f, 0.7f);
}
