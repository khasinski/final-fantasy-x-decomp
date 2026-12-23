#include "common.h"

extern float D_01B00738;
extern int D_01B008B8;

extern void Sg_FilterAdd(int, int, int, int);

/* Compiled as int, but there is no result: the ring dispatcher does not use it. */
int effect_filter_fade_out_start(int entry_arg)
{
    D_01B008B8 = 128;
    NO_RESULT;
}

int effect_filter_fade_out_step(void)
{
    int t;
    D_01B008B8 = (int)((float)D_01B008B8 - (128.0f / D_01B00738));
    t = D_01B008B8;
    D_01B008B8 = (t < 0) ? 0 : ((t > 128) ? 128 : t);
    Sg_FilterAdd(0x60, 0x60, 0x60, D_01B008B8);
    return D_01B008B8 != 0;
}
